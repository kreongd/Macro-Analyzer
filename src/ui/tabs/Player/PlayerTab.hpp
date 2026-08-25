#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/binding/LevelDownloadDelegate.hpp>
#include <Geode/binding/MusicDownloadDelegate.hpp>
#include <Geode/binding/CustomSongDelegate.hpp>
#include <Geode/binding/SongPlaybackDelegate.hpp>
#include "../../../Replay.hpp"
#include "PlayerSettingsPopup.hpp"
#include <Geode/binding/LevelSettingsObject.hpp>

using namespace geode::prelude;

class PlayerTab : public CCNode, public LevelDownloadDelegate, public MusicDownloadDelegate, public CustomSongDelegate, public SongPlaybackDelegate {
protected:
    bool init(float width, float height);
    void update(float dt) override;
    void onTogglePlay(CCObject* sender);
    void onSlide(SliderNode* sender, float value);
    void updateTimeLabel();
    void updateButtonIndicators(bool playSounds);
    void rebuildTimeline();
    void updateTimelineDraw();
    void onOpenSettings(CCObject* sender);

    void levelDownloadFinished(GJGameLevel* level) override;
    void levelDownloadFailed(int errorCode) override;
    void downloadSongFinished(int id) override;
    void downloadSongFailed(int id, GJSongError errorType) override;
    void onPlayback(SongInfoObject* object) override;

    void resolveLevelSong();
    void loadOfficialTrack();
    void loadCustomSong();
    void startSongStream(std::string const& path);
    void seekSong();
    void downloadSongFallback(int songID);
    void resolveSongOffset(GJGameLevel* level);

    Replay m_replay;
    bool m_hasReplay = false;
    bool m_playing = false;
    double m_currentTimeMs = 0;
    float m_lastScrubberValue = -1.f;
    float m_barMaxWidth = 0.f;
    float m_barHeight = 0.f;
    size_t m_lastFrameIndex = 0;
    bool m_prevJump = false;
    bool m_prevLeft = false;
    bool m_prevRight = false;
    FMOD::Sound* m_releaseSound = nullptr;
    FMOD::Sound* m_clickSound = nullptr;
    GJGameLevel* m_level = nullptr;
    bool m_hasSong = false;
    bool m_songStarted = false;
    std::string m_songPath;
    double m_songOffsetMs = 0.0;
    arc::TaskHandle<void> m_songFallbackHandle;
    CCSprite* m_customThumb = nullptr;
    std::vector<std::pair<double, double>> m_timelineIntervals;
    CCDrawNode* m_timelineTrack = nullptr;
    CCLayerColor* m_timelinePlayhead = nullptr;
    float m_timelineViewportWidth = 0.f;
    float m_timelineViewportHeight = 30.f;
    float m_timelinePixelsPerSecond = 300.f;

    SliderNode* m_scrubber = nullptr;
    CCLabelBMFont* m_timeLabel = nullptr;
    geode::LoadingSpinner* m_loadingSpinner = nullptr;
    CCMenuItemSpriteExtra* m_playBtn = nullptr;
    CCMenuItemSpriteExtra* m_settingsBtn = nullptr;
    CCLayerColor* m_jumpIndicator = nullptr;
    CCLayerColor* m_leftIndicator = nullptr;
    CCLayerColor* m_rightIndicator = nullptr;
    CCLabelBMFont* m_jumpLabel = nullptr;
    CCLabelBMFont* m_leftLabel = nullptr;
    CCLabelBMFont* m_rightLabel = nullptr;

public:
    ~PlayerTab() override;
    static PlayerTab* create(float width, float height);
    void populate(Replay const& replay);
    void pausePlayback();
};