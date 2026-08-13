#include "PlayerTab.hpp"
#include <fmt/format.h>

bool PlayerTab::init(float width, float height) {
    if (!CCNode::init()) return false;
    this->setContentSize({width, height});
    this->scheduleUpdate();

    m_scrubber = SliderNode::create([this](SliderNode* sender, float value) {
        onSlide(sender, value);
    });
    m_scrubber->setContentSize({width - 90.f, 12.f});
    m_scrubber->setPosition(width / 2.f, height - 40.f);
    this->addChild(m_scrubber);
    m_scrubber->setVisible(false);

    m_timeLabel = CCLabelBMFont::create("0.0s / 0.0s", "chatFont.fnt");
    m_timeLabel->setScale(0.4f);
    m_timeLabel->setPosition(width / 2.f, height - 60.f);
    this->addChild(m_timeLabel);
    m_timeLabel->setVisible(false);

    float shiftX = 20.f;
    auto menu = CCMenu::create();
    menu->setPosition(0.f, 0.f);

    auto playIcon =
    geode::CircleButtonSprite::createWithSpriteFrameName("icon_arrow_right.png"_spr, 0.7f,
    geode::CircleBaseColor::Green, geode::CircleBaseSize::Small);
    m_playBtn = CCMenuItemSpriteExtra::create(
        playIcon, this, menu_selector(PlayerTab::onTogglePlay)
    );
    m_playBtn->setScale(0.5f);
    m_playBtn->setPosition(20.f, height - 40.f);
    menu->addChild(m_playBtn);
    m_playBtn->setVisible(false);

    auto settingsIcon = geode::CircleButtonSprite::create(
        CCSprite::createWithSpriteFrameName("geode.loader/settings.png"), geode::CircleBaseColor::Green, geode::CircleBaseSize::Small
    );
    m_settingsBtn = CCMenuItemSpriteExtra::create(
        settingsIcon, this, menu_selector(PlayerTab::onOpenSettings)
    );
    m_settingsBtn->setScale(0.6f);
    m_settingsBtn->setPosition(width - 20.f, 20.f);
    menu->addChild(m_settingsBtn);

    this->addChild(menu);

    float indicatorY = height - 120.f;
    float spacing = 70.f;

    m_jumpIndicator = CCLayerColor::create(ccc4(60, 60, 65, 255), 40.f, 40.f);
    m_jumpIndicator->setAnchorPoint({0.5f, 0.5f});
    m_jumpIndicator->setPosition(width / 2.f - shiftX, indicatorY);
    this->addChild(m_jumpIndicator);
    m_jumpIndicator->setVisible(false);

    auto jumpArrow = CCSprite::createWithSpriteFrameName("icon_arrow_up.png"_spr);
    jumpArrow->setScale(0.35f);
    jumpArrow->setPosition(m_jumpIndicator->getContentSize() / 2.f);
    m_jumpIndicator->addChild(jumpArrow);

    m_jumpLabel = CCLabelBMFont::create("Jump", "chatFont.fnt");
    m_jumpLabel->setScale(0.35f);
    m_jumpLabel->setPosition(width / 2.f - shiftX, indicatorY - 30.f);
    this->addChild(m_jumpLabel);
    m_jumpLabel->setVisible(false);

    m_rightIndicator = CCLayerColor::create(ccc4(60, 60, 65, 255), 40.f, 40.f);
    m_rightIndicator->setAnchorPoint({0.5f, 0.5f});
    m_rightIndicator->setPosition(width / 2.f + spacing - shiftX, indicatorY);
    this->addChild(m_rightIndicator);
    m_rightIndicator->setVisible(false);

    auto rightArrow = CCSprite::createWithSpriteFrameName("icon_arrow_right.png"_spr);
    rightArrow->setScale(0.35f);
    rightArrow->setPosition(m_rightIndicator->getContentSize() / 2.f);
    m_rightIndicator->addChild(rightArrow);

    m_rightLabel = CCLabelBMFont::create("Right", "chatFont.fnt");
    m_rightLabel->setScale(0.35f);
    m_rightLabel->setPosition(width / 2.f + spacing - shiftX, indicatorY - 30.f);
    this->addChild(m_rightLabel);
    m_rightLabel->setVisible(false);

    m_leftIndicator = CCLayerColor::create(ccc4(60, 60, 65, 255), 40.f, 40.f);
    m_leftIndicator->setAnchorPoint({0.5f, 0.5f});
    m_leftIndicator->setPosition(width / 2.f - spacing - shiftX, indicatorY);
    this->addChild(m_leftIndicator);
    m_leftIndicator->setVisible(false);

    auto leftArrow = CCSprite::createWithSpriteFrameName("icon_arrow_left.png"_spr);
    leftArrow->setScale(0.35f);
    leftArrow->setPosition(m_leftIndicator->getContentSize() / 2.f);
    m_leftIndicator->addChild(leftArrow);

    m_leftLabel = CCLabelBMFont::create("Left", "chatFont.fnt");
    m_leftLabel->setScale(0.35);
    m_leftLabel->setPosition(width / 2.f - spacing - shiftX, indicatorY - 30.f);
    this->addChild(m_leftLabel);
    m_leftLabel->setVisible(false);

    auto clickPath = (Mod::get()->getResourcesDir() / "click.wav").string();
    auto releasePath = (Mod::get()->getResourcesDir() / "release.wav").string();
    FMODAudioEngine::sharedEngine()->m_system->createSound(clickPath.c_str(), FMOD_2D, nullptr, &m_clickSound);
    FMODAudioEngine::sharedEngine()->m_system->createSound(releasePath.c_str(), FMOD_2D, nullptr, &m_releaseSound);
    return true;
}

PlayerTab* PlayerTab::create(float width, float height) {
    auto ret = new PlayerTab();
    if (ret->init(width, height)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void PlayerTab::populate(Replay const& replay) {
    m_replay = replay;
    m_hasReplay = true;
    m_playing = false;
    m_currentTimeMs = 0;

    m_scrubber->setVisible(true);
    m_timeLabel->setVisible(true);
    m_playBtn->setVisible(true);
    m_jumpIndicator->setVisible(true);

    bool showLeftRight = replay.platformer;
    m_leftIndicator->setVisible(showLeftRight);
    m_rightIndicator->setVisible(showLeftRight);

    m_scrubber->setMin(0.f);
    m_scrubber->setMax((float)replay.duration);
    m_scrubber->setValue(0.f);

    auto icon =
    geode::CircleButtonSprite::createWithSpriteFrameName("icon_arrow_right.png"_spr, 0.7f,
    geode::CircleBaseColor::Green, geode::CircleBaseSize::Small);
    m_playBtn->setNormalImage(icon);
    m_playBtn->setScale(0.5f);

    updateTimeLabel();
    updateButtonIndicators(false);
}

void PlayerTab::update(float dt) {
    if (!m_hasReplay || !m_playing) return;

    m_currentTimeMs += dt * 1000.0;
    if (m_currentTimeMs >= m_replay.duration) {
        m_currentTimeMs = m_replay.duration;
        m_playing = false;
        auto icon =
        geode::CircleButtonSprite::createWithSpriteFrameName("icon_arrow_right.png"_spr, 0.7f,
            geode::CircleBaseColor::Green, geode::CircleBaseSize::Small);
        m_playBtn->setNormalImage(icon);
        m_playBtn->setScale(0.5f);
    }

    updateButtonIndicators(true);
    m_scrubber->setValue((float)m_currentTimeMs);
    updateTimeLabel();
}

void PlayerTab::onTogglePlay(CCObject* sender) {
    if (!m_hasReplay) return;

    m_playing = !m_playing;
    if (m_playing && m_currentTimeMs >= m_replay.duration) {
        m_currentTimeMs = 0;
    }

    auto icon = geode::CircleButtonSprite::createWithSpriteFrameName(
        m_playing ? "icon_pause.png"_spr : "icon_arrow_right.png"_spr,
        0.7f, geode::CircleBaseColor::Green, geode::CircleBaseSize::Small
    );
    m_playBtn->setNormalImage(icon);
    m_playBtn->setScale(0.5f);
}

void PlayerTab::onOpenSettings(CCObject* sender) {
    PlayerSettingsPopup::create()->show();
}

void PlayerTab::onSlide(SliderNode* sender, float value) {
    m_currentTimeMs = value;
    updateTimeLabel();
    updateButtonIndicators(false);
}

void PlayerTab::updateTimeLabel() {
    if (!m_hasReplay) return;
    m_timeLabel->setString(
        fmt::format("{:.1f}s / {:.1f}s", m_currentTimeMs / 1000.0, m_replay.duration / 1000.0).c_str()
    );
}

void PlayerTab::updateButtonIndicators(bool playSounds) {
    if (!m_hasReplay) return;

    bool jump = false, left = false, right = false;
    for (auto& frame : m_replay.frames) {
        if (frame.timeStampMs > m_currentTimeMs) break;
        if (frame.player2) continue;
        if (frame.button == 1) jump = frame.down;
        else if (frame.button == 2) left = frame.down;
        else if (frame.button == 3) right = frame.down;
    }

    if (playSounds) {
        FMOD::Channel* channel = nullptr;
        if (jump != m_prevJump) FMODAudioEngine::sharedEngine()->m_system->playSound(jump ? m_clickSound : m_releaseSound, nullptr, false, &channel);
        if (channel) channel->setVolume(Mod::get()->getSettingValue<float>("click-volume"));
        if (left != m_prevLeft)FMODAudioEngine::sharedEngine()->m_system->playSound(left ? m_clickSound : m_releaseSound, nullptr, false, &channel);
        if (channel)channel->setVolume(Mod::get()->getSettingValue<float>("click-volume"));
        if (right != m_prevRight)FMODAudioEngine::sharedEngine()->m_system->playSound(right ? m_clickSound : m_releaseSound, nullptr, false, &channel);
        if (channel)channel->setVolume(Mod::get()->getSettingValue<float>("click-volume"));
    }

    m_prevJump = jump;
    m_prevLeft = left;
    m_prevRight = right;

    m_jumpIndicator->setColor(jump ? ccColor3B{140, 255, 140} : ccColor3B{60, 60, 65});
    m_leftIndicator->setColor(left ? ccColor3B{120, 230, 255} : ccColor3B{60, 60, 65});
    m_rightIndicator->setColor(right ? ccColor3B{255, 140, 255} : ccColor3B{60, 60, 65});
}