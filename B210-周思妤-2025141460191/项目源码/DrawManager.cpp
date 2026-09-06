#include "DrawManager.h"
#include <algorithm>
#include <numeric>

DrawManager::DrawManager()
{
    std::random_device rd;
    m_rng.seed(rd());
}

void DrawManager::loadParticipants(const std::vector<Participant>& list)
{
    m_participants = list;
}

void DrawManager::setDrawCount(int num)
{
    m_drawCount = num > 0 ? num : 1;
}

void DrawManager::setAllowRepeat(bool allow)
{
    m_allowRepeat = allow;
}

void DrawManager::setUseWeight(bool use)
{
    m_useWeight = use;
}

void DrawManager::resetAllStatus()
{
    for (auto& p : m_participants)
        p.isWinner = false;
}

DrawResult DrawManager::draw()
{
    DrawResult res;
    res.success = false;

    if (m_participants.empty())
    {
        res.msg = "名单为空，无法抽奖";
        return res;
    }

    std::vector<Participant*> candidates;
    for (auto& p : m_participants)
    {
        if (m_allowRepeat || !p.isWinner)
            candidates.push_back(&p);
    }

    if (candidates.empty())
    {
        res.msg = "所有人员均已中奖";
        return res;
    }

    res.success = true;

    if (!m_useWeight)
    {
        std::shuffle(candidates.begin(), candidates.end(), m_rng);
        int take = std::min((int)m_drawCount, (int)candidates.size());
        for (int i = 0; i < take; ++i)
        {
            candidates[i]->isWinner = true;
            res.winners.push_back(*candidates[i]);
        }
    }
    else
    {
        int need = m_drawCount;
        while (need > 0 && !candidates.empty())
        {
            int totalW = 0;
            for (auto ptr : candidates)
                totalW += ptr->weight > 0 ? ptr->weight : 1;

            std::uniform_int_distribution<int> dist(0, totalW - 1);
            int randVal = dist(m_rng);
            int cur = 0, selIdx = 0;

            for (; selIdx < candidates.size(); ++selIdx)
            {
                int w = candidates[selIdx]->weight > 0 ? candidates[selIdx]->weight : 1;
                cur += w;
                if (randVal < cur) break;
            }

            auto selected = candidates[selIdx];
            selected->isWinner = true;
            res.winners.push_back(*selected);

            if (!m_allowRepeat)
                candidates.erase(candidates.begin() + selIdx);
            need--;
        }
    }
    res.msg = "抽奖成功";
    return res;
}
