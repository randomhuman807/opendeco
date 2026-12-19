#pragma once

#include <Geode/Geode.hpp>
#include <filesystem>
#include <optional>

using namespace geode::prelude;

// The Open Deco prompt window.
// Note: written against the Geode v4 Popup<> API (setup() override + initAnchored).
class OpenDecoPopup : public Popup<> {
protected:
    TextInput* m_promptInput = nullptr;
    CCLabelBMFont* m_imageLabel = nullptr;
    std::optional<std::filesystem::path> m_imagePath;
    EventListener<Task<Result<std::filesystem::path>>> m_pickListener;

    bool setup() override;

    void onPickImage(CCObject*);
    void onClearImage(CCObject*);
    void onGenerate(CCObject*);
    void onPickResult(Task<Result<std::filesystem::path>>::Event* event);
    void updateImageLabel();

public:
    static OpenDecoPopup* create();
};
