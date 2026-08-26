#include "ConvertTab.hpp"
#include "../../../writers/Json/JsonWriter.hpp"
#include "../../../writers/Gdr2/Gdr2Writer.hpp"
#include "../../../writers/Gdr/GdrWriter.hpp"
#include <Geode/utils/file.hpp>

bool ConvertTab::init(float width, float height) {
    if (!CCNode::init()) return false;
    this->setContentSize({width, height});

    auto title = CCLabelBMFont::create("Convert Replay", "goldFont.fnt");
    title->setScale(0.6f);
    title->setPosition(width / 2.f, height - 40.f);
    this->addChild(title);

    auto menu = CCMenu::create();
    menu->setPosition(0.f, 0.f);

    auto jsonBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Export JSON"),
        this, menu_selector(ConvertTab::onExportJson)
    );
    jsonBtn->setPosition(width / 2.f, height - 100.f);
    menu->addChild(jsonBtn);

    auto gdr2Btn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Export GDR2"),
        this, menu_selector(ConvertTab::onExportGdr2)
    );
    gdr2Btn->setPosition(width / 2.f, height - 150.f);
    menu->addChild(gdr2Btn);

    auto gdrBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Export GDR"),
        this, menu_selector(ConvertTab::onExportGdr)
    );
    gdrBtn->setPosition(width / 2.f, height - 200.f);
    menu->addChild(gdrBtn);

    this->addChild(menu);

    m_statusLabel = CCLabelBMFont::create("", "chatFont.fnt");
    m_statusLabel->setScale(0.45f);
    m_statusLabel->setPosition(width / 2.f, height - 240.f);
    this->addChild(m_statusLabel);

    return true;
}

ConvertTab* ConvertTab::create(float width, float height) {
    auto ret = new ConvertTab();
    if (ret->init(width, height)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void ConvertTab::populate(Replay const& replay) {
    m_replay = replay;
    m_hasReplay = true;
    m_statusLabel->setString("");
}

void ConvertTab::onExportJson(CCObject* sender) {
    if (!m_hasReplay) return;

    file::FilePickOptions options = {
        .defaultPath = std::filesystem::path(m_replay.fileName + ".json"),
        .filters = { { .description = "JSON Replay", .files = { "*.json" } } }
    };

    auto future = file::pick(file::PickMode::SaveFile, options);
    m_saveHandle = geode::async::spawn(
        std::move(future),
        [self = Ref<ConvertTab>(this)](file::PickResult result) {
            if (!result) {
                self->m_statusLabel->setString("Save Failed");
                return;
            }
            auto path = result.unwrap();
            if (!path.has_value()) return;

            auto writeResult = JsonWriter::write(self->m_replay, path.value());
            if (!writeResult) {
                self->m_statusLabel->setString(("Error: "+writeResult.unwrapErr()).c_str());
                return;
            }
            self->m_statusLabel->setString("Saved!");
        }
    );
}

void ConvertTab::onExportGdr2(CCObject* sender) {
    if (!m_hasReplay) return;

    file::FilePickOptions options = {
        .defaultPath = std::filesystem::path(m_replay.fileName + ".gdr2"),
        .filters = { { .description = "GDR2 Replay", .files = { "*.gdr2" } } }
    };

    auto future = file::pick(file::PickMode::SaveFile, options);
    m_saveHandle = geode::async::spawn(
        std::move(future),
        [self = Ref<ConvertTab>(this)](file::PickResult result) {
            if (!result) {
                self->m_statusLabel->setString("Save Failed...");
                return;
            }
            auto path = result.unwrap();
            if (!path.has_value()) return;

            auto writeResult = Gdr2Writer::write(self->m_replay, path.value());
            if (!writeResult) {
                self->m_statusLabel->setString(("Error: "+writeResult.unwrapErr()).c_str());
                return;
            }
            self->m_statusLabel->setString("Saved!");
        }
    );
}

void ConvertTab::onExportGdr(CCObject* sender) {
    if (!m_hasReplay) return;

    file::FilePickOptions options = {
        .defaultPath = std::filesystem::path(m_replay.fileName + ".gdr"),
        .filters = { { .description = "GDR Replay", .files = { "*.gdr" } } }
    };

    auto future = file::pick(file::PickMode::SaveFile, options);
    m_saveHandle = geode::async::spawn(
        std::move(future),
        [self = Ref<ConvertTab>(this)](file::PickResult result) {
            if (!result) {
                self->m_statusLabel->setString("Save Failed...");
                return;
            }
            auto path = result.unwrap();
            if (!path.has_value()) return;

            auto writeResult = GdrWriter::write(self->m_replay, path.value());
            if (!writeResult) {
                self->m_statusLabel->setString(("Error: "+writeResult.unwrapErr()).c_str());
                return;
            }
            self->m_statusLabel->setString("Saved!");
        }
    );
}