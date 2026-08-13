#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include "../../../Replay.hpp"
#include "PlayerSettingsPopup.hpp"

using namespace geode::prelude;

class PlayerTab : public CCNode {
protected:
    bool init(float width, float height);
    void update(float dt) override;
    void onTogglePlay(CCObject* sender);
    void onSlide(SliderNode* sender, float value);
    void updateTimeLabel();
    void updateButtonIndicators(bool playSounds);
    void onOpenSettings(CCObject* sender);

    Replay m_replay;
    bool m_hasReplay = false;
    bool m_playing = false;
    double m_currentTimeMs = 0;
    bool m_prevJump = false;
    bool m_prevLeft = false;
    bool m_prevRight = false;
    FMOD::Sound* m_releaseSound = nullptr;
    FMOD::Sound* m_clickSound = nullptr;

    SliderNode* m_scrubber = nullptr;
    CCLabelBMFont* m_timeLabel = nullptr;
    CCMenuItemSpriteExtra* m_playBtn = nullptr;
    CCMenuItemSpriteExtra* m_settingsBtn = nullptr;
    CCLayerColor* m_jumpIndicator = nullptr;
    CCLayerColor* m_leftIndicator = nullptr;
    CCLayerColor* m_rightIndicator = nullptr;
    CCLabelBMFont* m_jumpLabel = nullptr;
    CCLabelBMFont* m_leftLabel = nullptr;
    CCLabelBMFont* m_rightLabel = nullptr;

public:
    static PlayerTab* create(float width, float height);
    void populate(Replay const& replay);
};