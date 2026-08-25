#pragma once
#include <Geode/Geode.hpp>
#include "../../../Replay.hpp"

using namespace geode::prelude;

class ConvertTab : public CCNode {
protected:
    bool init(float width, float height);
    void onExportJson(CCObject* sender);
    void onExportGdr2(CCObject* sender);
    void onExportGdr(CCObject* sender);

    Replay m_replay;
    bool m_hasReplay = false;
    CCLabelBMFont* m_statusLabel = nullptr;
    arc::TaskHandle<void> m_saveHandle;

public:
    static ConvertTab* create(float width, float height);
    void populate(Replay const& replay);
};