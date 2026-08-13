#include "PlayerSettingsPopup.hpp"
#include <fmt/format.h>

bool PlayerSettingsPopup::init() {
    if (!Popup::init(280.f, 150.f)) return false;

    this->setTitle("Player Settings");

    float width = m_mainLayer->getContentSize().width;
    float height = m_mainLayer->getContentSize().height;

    m_volumeSlider = SliderNode::create([this](SliderNode* sender, float value) {
        onVolumeSlide(sender, value);
    });
    m_volumeSlider->setContentSize({width - 40.f, 12.f});
    m_volumeSlider->setPosition(width / 2.f, height - 50.f);
    m_volumeSlider->setMin(0.f);
    m_volumeSlider->setMax(14.f);
    m_mainLayer->addChild(m_volumeSlider);

    m_volumeLabel = CCLabelBMFont::create("", "chatFont.fnt");
    m_volumeLabel->setScale(0.4f);
    m_volumeLabel->setPosition(width / 2.f, height - 75.f);
    m_mainLayer->addChild(m_volumeLabel);

    m_volumeSlider->setSlideCallback([](SliderNode*, float) {});
    m_volumeSlider->setValue(Mod::get()->getSettingValue<float>("click-volume"));
    m_volumeSlider->setSlideCallback([this](SliderNode* sender, float value) {
        onVolumeSlide(sender, value); });
    updateVolumeLabel();

    m_overrideToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(PlayerSettingsPopup::onToggleOverride), 0.6f
    );
    m_overrideToggle->toggle(Mod::get()->getSettingValue<bool>("volume-override"));
    auto toggleMenu = CCMenu::create();
    toggleMenu->setPosition(30.f, 40.f);
    toggleMenu->addChild(m_overrideToggle);
    m_mainLayer->addChild(toggleMenu);

    auto overrideLabel = CCLabelBMFont::create("Volume Override", "chatFont.fnt");
    overrideLabel->setScale(0.35f);
    overrideLabel->setAnchorPoint({0.f, 0.5f});
    overrideLabel->setPosition(50.f, 40.f);
    m_mainLayer->addChild(overrideLabel);

    m_volumeInput = TextInput::create(70.f, "Volume", "chatFont.fnt");
    m_volumeInput->setPosition(width - 50.f, 40.f);
    m_volumeInput->setString(fmt::format("{:.1f}", Mod::get()->getSettingValue<float>("click-volume")));
    m_volumeInput->setFilter("0123456789.");
    m_volumeInput->setCallback([this](std::string const& str) {
        auto result = geode::utils::numFromString<float>(str);
        if (result.isOk()) {
            Mod::get()->setSettingValue<float>("click-volume", result.unwrap());
            updateVolumeLabel();
        }
    });
    m_mainLayer->addChild(m_volumeInput);
    m_volumeInput->setVisible(Mod::get()->getSettingValue<bool>("volume-override"));

    return true;
}

PlayerSettingsPopup* PlayerSettingsPopup::create() {
    auto ret = new PlayerSettingsPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void PlayerSettingsPopup::onVolumeSlide(SliderNode* sender, float value) {
    Mod::get()->setSettingValue<float>("click-volume", value);
    updateVolumeLabel();
}

void PlayerSettingsPopup::onToggleOverride(CCObject* sender) {
    bool enabled = !Mod::get()->getSettingValue<bool>("volume-override");
    Mod::get()->setSettingValue<bool>("volume-override", enabled);
    m_volumeInput->setVisible(enabled);
}


void PlayerSettingsPopup::updateVolumeLabel() {
    float value = Mod::get()->getSettingValue<float>("click-volume");
    m_volumeLabel->setString(fmt::format("Click Volume: {:.1f}", value).c_str());
}