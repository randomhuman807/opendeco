#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "OpenDecoPopup.hpp"

using namespace geode::prelude;

// Open Deco v0.2.0
// Adds the editor button, the prompt window, and the reference-image picker.
// Selection capture, AI generation, previews, and object insertion come later.

class $modify(OpenDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({winSize.width - 58.f, winSize.height - 42.f});
        menu->setZOrder(1000);

        auto buttonSprite = ButtonSprite::create("OPEN DECO");
        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(OpenDecoEditorUI::onOpenDeco)
        );

        menu->addChild(button);
        this->addChild(menu);

        return true;
    }

    void onOpenDeco(CCObject*) {
        OpenDecoPopup::create()->show();
    }
};
