#include "OpenDecoPopup.hpp"
#include "DecoRequest.hpp"

#include <Geode/utils/file.hpp>

using namespace opendeco;

OpenDecoPopup* OpenDecoPopup::create() {
    auto ret = new OpenDecoPopup();
    if (ret->initAnchored(380.f, 240.f)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool OpenDecoPopup::setup() {
    this->setTitle("Open Deco");

    // Instruction label
    auto hint = CCLabelBMFont::create("Describe the decoration you want:", "bigFont.fnt");
    hint->setScale(0.42f);
    m_mainLayer->addChildAtPosition(hint, Anchor::Center, {0.f, 62.f});

    // Prompt text input
    m_promptInput = TextInput::create(320.f, "e.g. glowing neon city, purple and cyan", "chatFont.fnt");
    m_promptInput->setMaxCharCount(MAX_PROMPT_CHARS);
    m_promptInput->setString(Mod::get()->getSavedValue<std::string>("last-prompt", ""));
    m_mainLayer->addChildAtPosition(m_promptInput, Anchor::Center, {0.f, 30.f});

    // Reference image label
    m_imageLabel = CCLabelBMFont::create("", "chatFont.fnt");
    m_imageLabel->setScale(0.7f);
    m_mainLayer->addChildAtPosition(m_imageLabel, Anchor::Center, {0.f, -8.f});
    this->updateImageLabel();

    // Choose image button
    auto pickSpr = ButtonSprite::create("Choose Image");
    pickSpr->setScale(0.7f);
    auto pickBtn = CCMenuItemSpriteExtra::create(
        pickSpr, this, menu_selector(OpenDecoPopup::onPickImage)
    );
    m_buttonMenu->addChildAtPosition(pickBtn, Anchor::Center, {-60.f, -40.f});

    // Clear image button
    auto clearSpr = ButtonSprite::create("Clear");
    clearSpr->setScale(0.7f);
    auto clearBtn = CCMenuItemSpriteExtra::create(
        clearSpr, this, menu_selector(OpenDecoPopup::onClearImage)
    );
    m_buttonMenu->addChildAtPosition(clearBtn, Anchor::Center, {60.f, -40.f});

    // Generate button
    auto genSpr = ButtonSprite::create("Generate");
    auto genBtn = CCMenuItemSpriteExtra::create(
        genSpr, this, menu_selector(OpenDecoPopup::onGenerate)
    );
    m_buttonMenu->addChildAtPosition(genBtn, Anchor::Bottom, {0.f, 28.f});

    return true;
}

void OpenDecoPopup::updateImageLabel() {
    if (m_imagePath) {
        m_imageLabel->setString(
            ("Reference: " + m_imagePath->filename().string()).c_str()
        );
    }
    else {
        m_imageLabel->setString("No reference image (optional)");
    }
}

void OpenDecoPopup::onPickImage(CCObject*) {
    file::FilePickOptions options;
    options.filters.push_back({"Images", {"*.png", "*.jpg", "*.jpeg"}});

    m_pickListener.bind(this, &OpenDecoPopup::onPickResult);
    m_pickListener.setFilter(file::pick(file::PickMode::OpenFile, options));
}

void OpenDecoPopup::onPickResult(Task<Result<std::filesystem::path>>::Event* event) {
    auto value = event->getValue();
    if (!value) {
        return; // still running, or cancelled
    }

    if (value->isErr()) {
        FLAlertLayer::create("Open Deco", "Could not open the file picker.", "OK")->show();
        return;
    }

    auto path = value->unwrap();
    auto check = validateReferenceImage(path);
    if (!check.ok) {
        FLAlertLayer::create("Open Deco", sanitizeForAlert(check.message), "OK")->show();
        return;
    }

    m_imagePath = path;
    this->updateImageLabel();
}

void OpenDecoPopup::onClearImage(CCObject*) {
    m_imagePath.reset();
    this->updateImageLabel();
}

void OpenDecoPopup::onGenerate(CCObject*) {
    DecoRequest request;
    request.prompt = trim(m_promptInput->getString());
    request.referenceImage = m_imagePath;

    if (request.prompt.empty()) {
        FLAlertLayer::create(
            "Open Deco", "Please describe the decoration you want first.", "OK"
        )->show();
        return;
    }

    // Remember the prompt for next time.
    Mod::get()->setSavedValue<std::string>("last-prompt", request.prompt);

    std::string imageLine = request.referenceImage
        ? sanitizeForAlert(request.referenceImage->filename().string())
        : "none";

    FLAlertLayer::create(
        "Request ready",
        "<cy>Prompt:</c> " + sanitizeForAlert(request.prompt) + "\n"
        "<cy>Reference image:</c> " + imageLine + "\n\n"
        "<cr>No AI service is connected yet</c> (planned for a later milestone). "
        "Your level has not been changed.",
        "OK"
    )->show();

    // TODO (v0.3.0+): hand `request` to the selection reader and AI backend.
}
