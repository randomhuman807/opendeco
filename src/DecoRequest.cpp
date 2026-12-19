#include "DecoRequest.hpp"

#include <algorithm>
#include <cctype>
#include <system_error>

namespace opendeco {

    ValidationResult validateReferenceImage(std::filesystem::path const& path) {
        std::error_code ec;

        if (!std::filesystem::exists(path, ec) || ec) {
            return {false, "That file could not be found."};
        }
        if (!std::filesystem::is_regular_file(path, ec) || ec) {
            return {false, "That is not a regular file."};
        }

        auto ext = path.extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        if (ext != ".png" && ext != ".jpg" && ext != ".jpeg") {
            return {false, "Please choose a PNG or JPG image."};
        }

        auto size = std::filesystem::file_size(path, ec);
        if (ec) {
            return {false, "Could not read the file size."};
        }
        if (size > MAX_IMAGE_BYTES) {
            return {false, "That image is larger than 10 MB. Please choose a smaller one."};
        }

        return {true, ""};
    }

    std::string trim(std::string const& text) {
        auto const isSpace = [](unsigned char c) { return std::isspace(c) != 0; };
        auto begin = std::find_if_not(text.begin(), text.end(), isSpace);
        auto end = std::find_if_not(text.rbegin(), text.rend(), isSpace).base();
        if (begin >= end) {
            return "";
        }
        return std::string(begin, end);
    }

    std::string sanitizeForAlert(std::string text) {
        std::replace(text.begin(), text.end(), '<', '(');
        std::replace(text.begin(), text.end(), '>', ')');
        return text;
    }
}
