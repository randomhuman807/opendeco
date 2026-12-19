#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

namespace opendeco {

    constexpr std::size_t MAX_PROMPT_CHARS = 300;
    constexpr std::uintmax_t MAX_IMAGE_BYTES = 10ull * 1024ull * 1024ull; // 10 MB

    // Everything the future AI step will need, gathered in one place.
    struct DecoRequest {
        std::string prompt;
        std::optional<std::filesystem::path> referenceImage;
    };

    struct ValidationResult {
        bool ok = false;
        std::string message;
    };

    // Checks that the file exists, is a PNG/JPG, and is not too large.
    ValidationResult validateReferenceImage(std::filesystem::path const& path);

    // Trims whitespace from both ends.
    std::string trim(std::string const& text);

    // Replaces '<' so user text can't inject formatting tags into alert popups.
    std::string sanitizeForAlert(std::string text);
}
