#include "PlayerTab.hpp"
#include <fmt/format.h>
#include <algorithm>
#include <Geode/utils/web.hpp>
#include <Geode/utils/string.hpp>
#include <Geode/cocos/support/zip_support/ZipUtils.h>

static constexpr int kSongChannel = 4242;

static std::string urlDecode(std::string const& str) {
    std::string result;
    for (size_t i = 0; i < str.size(); i++) {
        if (str[i] == '%' && i + 2 < str.size()) {
            int value = std::stoi(str.substr(i + 1, 2), nullptr, 16);
            result += static_cast<char>(value);
            i += 2;
        } else if (str[i] == '+') {
            result += ' ';
        } else {
            result += str[i];
        }
    }
    return result;
}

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

    m_customThumb = CCSprite::create("geode.loader/sliderthumb.png");
    m_customThumb->setPosition(ccp(width / 2.f - (width - 90.f) / 2.f, height - 40.f));
    this->addChild(m_customThumb, 2);
    m_customThumb->setVisible(false);

    m_timeLabel = CCLabelBMFont::create("0.0s / 0.0s", "chatFont.fnt");
    m_timeLabel->setScale(0.4f);
    m_timeLabel->setPosition(width / 2.f, height - 60.f);
    this->addChild(m_timeLabel);
    m_timeLabel->setVisible(false);

    m_loadingSpinner = geode::LoadingSpinner::create(70.f);
    m_loadingSpinner->setPosition(width / 2.f, height / 2.f);
    this->addChild(m_loadingSpinner, 100);
    m_loadingSpinner->setVisible(false);

    float shiftX = 20.f;
    auto menu = CCMenu::create();
    menu->setPosition(0.f, 0.f);

    auto playIcon =
    geode::CircleButtonSprite::createWithSpriteFrameName("icon_arrow_right.png"_spr, 0.7f,
    geode::CircleBaseColor::Green, geode::CircleBaseSize::Small);
    m_playBtn = CCMenuItemSpriteExtra::create(
        playIcon, this, menu_selector(PlayerTab::onTogglePlay)
    );
    m_playBtn->setPosition(20.f, height - 40.f);
    m_playBtn->setScale(0.5f);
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

    m_timelineViewportWidth = width - 80.f;
    float timelineX = width / 2.f - m_timelineViewportWidth / 2.f;
    float timelineY = height - 200.f;

    m_timelineTrack = CCDrawNode::create();
    m_timelineTrack->setPosition(timelineX, timelineY);
    this->addChild(m_timelineTrack);
    m_timelineTrack->setVisible(false);

    m_timelinePlayhead = CCLayerColor::create(ccc4(255, 255, 255, 255), 2.f, m_timelineViewportHeight);
    m_timelinePlayhead->setPosition(timelineX + m_timelineViewportWidth / 2.f - 1.f, timelineY);
    this->addChild(m_timelinePlayhead, 10);
    m_timelinePlayhead->setVisible(false);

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

PlayerTab::~PlayerTab() {
    FMODAudioEngine::sharedEngine()->stopMusic(kSongChannel);

    MusicDownloadManager::sharedState()->removeMusicDownloadDelegate(this);

    auto glm = GameLevelManager::sharedState();
    if (glm->m_levelDownloadDelegate == this) {
        glm->m_levelDownloadDelegate = nullptr;
    }
}

void PlayerTab::populate(Replay const& replay) {
    m_replay = replay;
    m_hasReplay = true;
    m_playing = false;
    m_currentTimeMs = 0;

    if (m_songStarted) {
        FMODAudioEngine::sharedEngine()->stopMusic(kSongChannel);
    }
    m_hasSong = false;
    m_songOffsetMs = 0.0;
    m_songStarted = false;
    m_level = nullptr;
    MusicDownloadManager::sharedState()->removeMusicDownloadDelegate(this);

    m_scrubber->setVisible(true);
    m_timeLabel->setVisible(true);
    m_playBtn->setVisible(true);
    m_jumpIndicator->setVisible(true);
    m_timelineTrack->setVisible(true);
    m_timelinePlayhead->setVisible(true);

    bool showLeftRight = replay.platformer;
    m_leftIndicator->setVisible(showLeftRight);
    m_rightIndicator->setVisible(showLeftRight);

    m_scrubber->setMin(0.f);
    m_scrubber->setMax((float)replay.duration);
    m_scrubber->setValue(0.f);
    m_scrubber->setValue((float)replay.duration);
    m_barMaxWidth = m_scrubber->getBar()->getTextureRect().size.width;
    m_scrubber->setValue(0.f);

    m_scrubber->getThumb()->setOpacity(255);
    m_customThumb->setVisible(false);
    m_lastScrubberValue = -1.f;
    m_lastFrameIndex = 0;

    auto icon =
    geode::CircleButtonSprite::createWithSpriteFrameName("icon_arrow_right.png"_spr, 0.7f,
    geode::CircleBaseColor::Green, geode::CircleBaseSize::Small);
    m_playBtn->setNormalImage(icon);
    m_playBtn->setScale(0.5f);
    m_loadingSpinner->setVisible(true);
    m_playBtn->setEnabled(false);

    rebuildTimeline();
    updateTimeLabel();
    updateButtonIndicators(false);
    resolveLevelSong();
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
        if (m_hasSong) FMODAudioEngine::sharedEngine()->pauseMusic(kSongChannel);

        m_scrubber->setValue((float)m_currentTimeMs);
        m_scrubber->getThumb()->setOpacity(255);
        m_customThumb->setVisible(false);
        updateButtonIndicators(true);
        updateTimeLabel();
        updateTimelineDraw();
        return;
    }

    updateButtonIndicators(true);
    float percent = m_replay.duration > 0 ? (float)(m_currentTimeMs / m_replay.duration) : 0.f;

    auto bar = m_scrubber->getBar();
    auto rect = bar->getTextureRect();
    rect.size.width = m_barMaxWidth * percent;
    bar->setTextureRect(rect, bar->isTextureRectRotated(), rect.size);

    m_customThumb->setPositionX(m_scrubber->getPositionX() - m_scrubber->getContentSize().width / 2.f + m_scrubber->getContentSize().width * percent);
    updateTimeLabel();
    updateTimelineDraw();
}

void PlayerTab::onTogglePlay(CCObject* sender) {
    if (!m_hasReplay) return;

    m_playing = !m_playing;
    if (m_playing && m_currentTimeMs >= m_replay.duration) {
        m_currentTimeMs = 0;
    }

    if (m_hasSong) {
        auto audio = FMODAudioEngine::sharedEngine();
        if (m_playing) {
            if (!m_songStarted) {
                log::warn("onTogglePlay: starting song now, path={}", m_songPath);
                FMODAudioEngine::sharedEngine()->stopMusic(0);
                audio->playMusic(m_songPath, false, 0.3f, kSongChannel);
                m_songStarted = true;
                seekSong();
            } else {
                seekSong();
                audio->resumeMusic(kSongChannel);
            }
        } else {
            audio->pauseMusic(kSongChannel);
        }
    }

    if (m_playing) {
        m_scrubber->getThumb()->setOpacity(0);
        m_customThumb->setVisible(true);
        m_customThumb->setPositionX(m_scrubber->getPositionX() - m_scrubber->getContentSize().width / 2.f);
    } else {
        m_scrubber->setValue((float)m_currentTimeMs);
        m_scrubber->getThumb()->setOpacity(255);
        m_customThumb->setVisible(false);
    }
    if (m_hasSong && m_playing) {
        auto ch = FMODAudioEngine::sharedEngine()->getActiveMusicChannel(kSongChannel);
        if (ch) ch->setVolume(FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume());
    }

    auto icon = geode::CircleButtonSprite::createWithSpriteFrameName(
        m_playing ? "icon_pause.png"_spr : "icon_arrow_right.png"_spr,
        0.7f, geode::CircleBaseColor::Green, geode::CircleBaseSize::Small
    );
    m_playBtn->setNormalImage(icon);
    m_playBtn->setScale(0.5f);
}

void PlayerTab::pausePlayback() {
    if (!m_playing) return;
    m_playing = false;

    if (m_hasSong) {
        FMODAudioEngine::sharedEngine()->pauseMusic(kSongChannel);
    }

    m_scrubber->setValue((float)m_currentTimeMs);
    m_scrubber->getThumb()->setOpacity(255);
    m_customThumb->setVisible(false);

    auto icon = geode::CircleButtonSprite::createWithSpriteFrameName(
        "icon_arrow_right.png"_spr, 0.7f, geode::CircleBaseColor::Green, geode::CircleBaseSize::Small
    );
    m_playBtn->setNormalImage(icon);
    m_playBtn->setScale(0.5f);
}

void PlayerTab::onOpenSettings(CCObject* sender) {
    PlayerSettingsPopup::create()->show();
}

void PlayerTab::onSlide(SliderNode* sender, float value) {
    log::warn("onSlide fired via drag: value={}", value);
    m_lastFrameIndex = 0;
    m_currentTimeMs = value;

    updateTimeLabel();
    updateTimelineDraw();
    updateButtonIndicators(false);
    seekSong();
}

void PlayerTab::updateTimeLabel() {
    if (!m_hasReplay) return;
    m_timeLabel->setString(
        fmt::format("{:.1f}s / {:.1f}s", m_currentTimeMs / 1000.0, m_replay.duration / 1000.0).c_str()
    );
}

void PlayerTab::updateButtonIndicators(bool playSounds) {
    if (!m_hasReplay) return;

    bool jump = m_prevJump, left = m_prevLeft, right = m_prevRight;
    while (m_lastFrameIndex < m_replay.frames.size() && m_replay.frames[m_lastFrameIndex].timeStampMs <= m_currentTimeMs) {
        auto& frame = m_replay.frames[m_lastFrameIndex];
        if (frame.button == 1) jump = frame.down;
        else if (frame.button == 2) left = frame.down;
        else if (frame.button == 3) right = frame.down;
        m_lastFrameIndex++;
    }

    if (playSounds) {
        float clickVolume = Mod::get()->getSettingValue<float>("click-volume");
        FMOD::Channel* channel = nullptr;
        if (jump != m_prevJump) FMODAudioEngine::sharedEngine()->m_system->playSound(jump ? m_clickSound : m_releaseSound, nullptr, false, &channel);
        if (channel) channel->setVolume(clickVolume);
        if (left != m_prevLeft)FMODAudioEngine::sharedEngine()->m_system->playSound(left ? m_clickSound : m_releaseSound, nullptr, false, &channel);
        if (channel)channel->setVolume(clickVolume);
        if (right != m_prevRight)FMODAudioEngine::sharedEngine()->m_system->playSound(right ? m_clickSound : m_releaseSound, nullptr, false, &channel);
        if (channel)channel->setVolume(clickVolume);
    }

    m_prevJump = jump;
    m_prevLeft = left;
    m_prevRight = right;

    m_jumpIndicator->setColor(jump ? ccColor3B{140, 255, 140} : ccColor3B{60, 60, 65});
    m_leftIndicator->setColor(left ? ccColor3B{120, 230, 255} : ccColor3B{60, 60, 65});
    m_rightIndicator->setColor(right ? ccColor3B{255, 140, 255} : ccColor3B{60, 60, 65});
}

void PlayerTab::rebuildTimeline() {
    m_timelineTrack->clear();
    bool down = false;
    double startMs = 0;
    for (auto& frame : m_replay.frames) {
        if (frame.button != 1) continue;
        if (frame.down && !down) {
            startMs = frame.timeStampMs;
            down = true;
        } else if (!frame.down && down) {
            m_timelineIntervals.emplace_back(startMs, frame.timeStampMs);
            down = false;
        }
    }
    if (down) {
        m_timelineIntervals.emplace_back(startMs, m_replay.duration);
    }
    updateTimelineDraw();
}

void PlayerTab::updateTimelineDraw() {
    m_timelineTrack->clear();
    double windowStart = m_currentTimeMs - (m_timelineViewportWidth / 2.0) / m_timelinePixelsPerSecond * 1000.0;
    double windowEnd = m_currentTimeMs + (m_timelineViewportWidth / 2.0) / m_timelinePixelsPerSecond * 1000.0;

    for (auto& interval : m_timelineIntervals) {
        if (interval.second < windowStart || interval.first > windowEnd) continue;
        double segStart = std::max(interval.first, windowStart);
        double segEnd = std::min(interval.second, windowEnd);
        float x1 = m_timelineViewportWidth / 2.f + (float)((segStart - m_currentTimeMs) / 1000.0) * m_timelinePixelsPerSecond;
        float x2 = m_timelineViewportWidth / 2.f + (float)((segEnd - m_currentTimeMs) / 1000.0) * m_timelinePixelsPerSecond;
        m_timelineTrack->drawSegment({x1, m_timelineViewportHeight / 2.f}, {x2, m_timelineViewportHeight / 2.f}, m_timelineViewportHeight / 2.f, ccc4f(0.3f, 1.f, 0.3f, 1.f));
    }
}

void PlayerTab::resolveLevelSong() {
    log::warn("resolveLevelSong: levelId={}", m_replay.levelId);
    auto glm = GameLevelManager::sharedState();
    glm->m_levelDownloadDelegate = this;
    glm->downloadLevel(m_replay.levelId, false, -1);
}

void PlayerTab::levelDownloadFinished(GJGameLevel* level) {
    log::warn("levelDownloadFinished: songID={}", level->m_songID);
    if (level->m_levelID != m_replay.levelId) return;
    m_level = level;
    resolveSongOffset(level);
    if (m_level->m_songID == 0) {
        loadOfficialTrack();
    } else {
        loadCustomSong();
    }
}

void PlayerTab::resolveSongOffset(GJGameLevel* level) {
    m_songOffsetMs = 0.0;
    if (level->m_levelString.empty()) return;

    auto decompressed = ZipUtils::decompressString(level->m_levelString, false, -1);
    auto firstSemi = decompressed.find(';');
    auto settingsStr = firstSemi != std::string::npos ? decompressed.substr(0, firstSemi) : decompressed;

    auto parts = geode::utils::string::split(settingsStr, ",");
    for (size_t i = 0; i + 1 < parts.size(); i++) {
        if (parts[i] == "kA10") {
            m_songOffsetMs = std::stod(parts[i + 1]) * 1000.0;
            log::warn("resolveSongOffset: songOffset={}s", parts[i + 1]);
            break;
        }
    }
}

void PlayerTab::levelDownloadFailed(int errorCode) {
    log::warn("Failed to resolve level {} for song playback: {}", m_replay.levelId, errorCode);
}

void PlayerTab::loadOfficialTrack() {
    auto path = m_level->getAudioFileName();
    startSongStream(path);
}

void PlayerTab::loadCustomSong() {
    log::warn("loadCustomSong: songID={}", m_level->m_songID);
    auto mdm = MusicDownloadManager::sharedState();
    mdm->addMusicDownloadDelegate(this);

    int songID = m_level->m_songID;
    if (mdm->isSongDownloaded(songID)) {
        startSongStream(mdm->pathForSong(songID));
        return;
    }
    mdm->downloadSong(songID);
}

void PlayerTab::downloadSongFinished(int id) {
    if (!m_level || id != m_level->m_songID) return;
    startSongStream(MusicDownloadManager::sharedState()->pathForSong(id));
}

void PlayerTab::downloadSongFailed(int id, GJSongError errorType) {
    if (!m_level || id != m_level->m_songID) return;
    log::warn("Failed to download song {} for playback: {}, trying fallback", id, (int)errorType);
    downloadSongFallback(id);
}

void PlayerTab::downloadSongFallback(int songID) {
    auto self = Ref<PlayerTab>(this);
    auto future = geode::utils::web::WebRequest()
    .bodyString(fmt::format("secret=Wmfd2893gb7&songID={}", songID))
    .post("http://www.boomlings.com/database/getGJSongInfo.php");

    m_songFallbackHandle = geode::async::spawn(
        std::move(future),
        [self, songID](geode::utils::web::WebResponse response) {
            auto text = response.string().unwrapOr("");
            auto parts = geode::utils::string::split(text, "~|~");

            std::string downloadUrl;
            for (size_t i = 0; i + 1 < parts.size(); i += 2) {
                if (parts[i] == "10") {
                    downloadUrl = parts[i + 1];
                    break;
                }
            }
            if (downloadUrl.empty()) {
                log::warn("Fallback download: no URL found for song{}", songID);
                return;
            }
            downloadUrl = urlDecode(downloadUrl);

            auto fileFuture = geode::utils::web::WebRequest().get(downloadUrl);
            self->m_songFallbackHandle = geode::async::spawn(
                std::move(fileFuture),
                [self, songID](geode::utils::web::WebResponse fileResponse) {
                    if (!fileResponse.ok()) {
                        log::warn("Fallback download: bad response for song {}", songID);
                        return;
                    }
                    auto path = MusicDownloadManager::sharedState()->pathForSong(songID);
                    auto writeResult = fileResponse.into(path);
                    if (!writeResult) {
                        log::warn("Fallback download: failed to write file for song {}", songID);
                        return;
                    }
                    self->startSongStream(path);
                }
            );
        }
    );
}

void PlayerTab::onPlayback(SongInfoObject* object) {}

void PlayerTab::startSongStream(std::string const& path) {
    m_songPath = path;
    m_hasSong = true;
    m_loadingSpinner->setVisible(false);
    m_playBtn->setEnabled(true);
}

void PlayerTab::seekSong() {
    if (!m_hasSong) return;
    FMODAudioEngine::sharedEngine()->setMusicTimeMS((unsigned int)(m_currentTimeMs + m_songOffsetMs), false, kSongChannel);
}