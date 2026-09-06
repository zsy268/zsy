#ifndef DRAWMANAGER_H
#define DRAWMANAGER_H
#include "Participant.h"
#include <vector>
#include <random>

class DrawManager
{
public:
    DrawManager();
    void loadParticipants(const std::vector<Participant>& list);
    void setDrawCount(int num);
    void setAllowRepeat(bool allow);
    void setUseWeight(bool use);
    void resetAllStatus();
    DrawResult draw();

private:
    std::vector<Participant> m_participants;
    int m_drawCount = 1;
    bool m_allowRepeat = false;
    bool m_useWeight = false;
    std::mt19937 m_rng;
};

#endif // DRAWMANAGER_H
