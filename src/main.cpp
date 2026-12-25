#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cmath>
#include <map>

using namespace geode::prelude;

class $modify(PlayLayer) {
    struct Fields {
        struct DeathPointStats {
            unsigned int attemptsReached = 0;
            unsigned int attemptsPassed = 0;
        };

        static constexpr float kDeathPointSpacing = 30.f;

        std::vector<geode::Ref<GameObject>> m_startPosObjects;
        std::map<int, DeathPointStats> m_deathPoints;
        int m_startPosIdx = 0;
        bool m_canSwitch = true;
        float m_attemptStartX = 0.f;
    };

    void addObject(GameObject* obj) {
        PlayLayer::addObject(obj);

        if (!obj || obj->m_objectID != 31) return;

        auto* startPos = static_cast<StartPosObject*>(obj);
        if (startPos->m_startSettings && !startPos->m_startSettings->m_disableStartPos)
            m_fields->m_startPosObjects.push_back(obj);
    }

    void createObjectsFromSetupFinished() {
        PlayLayer::createObjectsFromSetupFinished();
        auto* f = m_fields.self();

        std::sort(f->m_startPosObjects.begin(), f->m_startPosObjects.end(),
            [](auto a, auto b) { return a->getPositionX() < b->getPositionX(); });

        this->setStartPosObject(nullptr);
        f->m_startPosIdx = 0;
        f->m_attemptStartX = 0.f;
        m_isTestMode = false;
        this->updateTestModeLabel();
    }

    void updateStartPos(float deathX) {
        auto* f = m_fields.self();
        if (!f->m_canSwitch || !std::isfinite(deathX) || deathX < 0.f) return;

        f->m_canSwitch = false;

        int deathPointKey = static_cast<int>(
            std::floor(deathX / Fields::kDeathPointSpacing + 0.5f)
        );
        f->m_deathPoints.try_emplace(deathPointKey);
        float weakestPointX = deathPointKey * Fields::kDeathPointSpacing;

        for (auto& [key, stats] : f->m_deathPoints) {
            float pointX = key * Fields::kDeathPointSpacing;
            float pointStart = std::max(
                0.f, pointX - Fields::kDeathPointSpacing / 2.f
            );
            float pointEnd = pointX + Fields::kDeathPointSpacing / 2.f;

            if (f->m_attemptStartX > pointStart || deathX < pointStart) continue;

            stats.attemptsReached++;
            if (deathX >= pointEnd)
                stats.attemptsPassed++;
        }

        unsigned int weakestReached = 0;
        float weakestRate = 1.f;
        for (auto const& [key, stats] : f->m_deathPoints) {
            if (stats.attemptsReached < 2) continue;

            float passRate = stats.attemptsPassed * 1.f / stats.attemptsReached;
            if (weakestReached == 0 || passRate < weakestRate) {
                weakestReached = stats.attemptsReached;
                weakestRate = passRate;
                weakestPointX = key * Fields::kDeathPointSpacing;
            }
        }

        float practicePointX = weakestReached >= 2
            ? std::max(0.f, weakestPointX - Fields::kDeathPointSpacing / 2.f)
            : deathX;

        int targetIdx = 0;
        for (int i = 0; i < static_cast<int>(f->m_startPosObjects.size()); i++) {
            if (f->m_startPosObjects[i]->getPositionX() <= practicePointX)
                targetIdx = i + 1;
            else
                break;
        }

        if (targetIdx == f->m_startPosIdx) {
            f->m_canSwitch = true;
            return;
        }

        f->m_startPosIdx = targetIdx;
        m_isTestMode = (targetIdx != 0);
        this->updateTestModeLabel();
        m_currentCheckpoint = nullptr;

        StartPosObject* target = (targetIdx > 0)
            ? static_cast<StartPosObject*>((GameObject*)f->m_startPosObjects[targetIdx - 1])
            : nullptr;

        this->setStartPosObject(target);
        f->m_attemptStartX = target ? target->getPositionX() : 0.f;

        if (m_isPracticeMode)
            this->resetLevelFromStart();

        this->resetLevel();
        this->startMusic();

        f->m_canSwitch = true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool isPlayerOne = player == m_player1;
        float deathX = isPlayerOne ? player->getPositionX() : 0.f;

        PlayLayer::destroyPlayer(player, object);

        if (isPlayerOne)
            updateStartPos(deathX);
    }
};