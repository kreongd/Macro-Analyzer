#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

class PlayerSettingsPopup : public Popup {
protected:
    bool init();
    SliderNode* m_volumeSlider = nullptr;
    CCLabelBMFont* m_volumeLabel = nullptr;
    TextInput* m_volumeInput = nullptr;
    CCMenuItemToggler* m_overrideToggle = nullptr;
    void onVolumeSlide(SliderNode* sender, float value);
    void onToggleOverride(CCObject* sender);
    void updateVolumeLabel();

public:
    static PlayerSettingsPopup* create();
};