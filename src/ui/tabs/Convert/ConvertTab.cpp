#include "ConvertTab.hpp"
#include "../../../writers/Json/JsonWriter.hpp"
#include "../../../writers/Gdr2/Gdr2Writer.hpp"
#include "../../../writers/Gdr/GdrWriter.hpp"
#include <Geode/utils/file.hpp>

using namespace geode::prelude;

bool ConvertTab::init(Replay const& replay) {
    if (!CCLayer::init()) return false;
    m_replay = replay;

    auto winSize = CCDirector::sharedDirector()->getWinSize();

    auto menu = CCMenu::create();
    menu->setPosition({0, 0});
    this->addChild(menu);

    // JSON button
    auto jsonBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Convert to JSON", "bigFont.fnt", "GJ_button_01.png", 0.6f),
        this,
        menu_selector(ConvertTab::onConvertJson)
    );
    jsonBtn->setPosition({winSize.width / 2, winSize.height / 2 + 40});
    menu->addChild(jsonBtn);

    // GDR2 button
    auto gdr2Btn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Convert to GDR2", "bigFont.fnt", "GJ_button_01.png", 0.6f),
        this,
        menu_selector(ConvertTab::onConvertGdr2)
    );
    gdr2Btn->setPosition({winSize.width / 2, winSize.height / 2});
    menu->addChild(gdr2Btn);

    // GDR button
    auto gdrBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Convert to GDR", "bigFont.fnt", "GJ_button_01.png", 0.6f),
        this,
        menu_selector(ConvertTab::onConvertGdr)
    );
    gdrBtn->setPosition({winSize.width / 2, winSize.height / 2 - 40});
    menu->addChild(gdrBtn);

    return true;
}

void ConvertTab::onConvertJson(CCObject*) {
    file::FilePickOptions options;
    options.filters = { { "JSON Files", { "*.json" } } };
    options.defaultPath = asp::fs::Path(m_replay.fileName + ".json");

    file::pick(file::PickMode::SaveFile, options).listen([this](auto result) {
        if (!result) return;
        auto path = result.unwrap();
        auto writeResult = JsonWriter::write(m_replay, path);
        if (writeResult) {
            FLAlertLayer::create("Success", "Saved as JSON", "OK")->show();
        } else {
            FLAlertLayer::create("Error", writeResult.unwrapErr(), "OK")->show();
        }
    });
}

void ConvertTab::onConvertGdr2(CCObject*) {
    file::FilePickOptions options;
    options.filters = { { "GDR2 Files", { "*.gdr2" } } };
    options.defaultPath = asp::fs::Path(m_replay.fileName + ".gdr2");

    file::pick(file::PickMode::SaveFile, options).listen([this](auto result) {
        if (!result) return;
        auto path = result.unwrap();
        auto writeResult = Gdr2Writer::write(m_replay, path);
        if (writeResult) {
            FLAlertLayer::create("Success", "Saved as GDR2", "OK")->show();
        } else {
            FLAlertLayer::create("Error", writeResult.unwrapErr(), "OK")->show();
        }
    });
}

void ConvertTab::onConvertGdr(CCObject*) {
    file::FilePickOptions options;
    options.filters = { { "GDR Files", { "*.gdr" } } };
    options.defaultPath = asp::fs::Path(m_replay.fileName + ".gdr");

    file::pick(file::PickMode::SaveFile, options).listen([this](auto result) {
        if (!result) return;
        auto path = result.unwrap();
        auto writeResult = GdrWriter::write(m_replay, path);
        if (writeResult) {
            FLAlertLayer::create("Success", "Saved as GDR", "OK")->show();
        } else {
            FLAlertLayer::create("Error", writeResult.unwrapErr(), "OK")->show();
        }
    });
}
