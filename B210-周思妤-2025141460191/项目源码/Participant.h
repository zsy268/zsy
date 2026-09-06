#ifndef PARTICIPANT_H
#define PARTICIPANT_H
#include <QString>
#include <vector>

struct Participant
{
    int id;
    QString name;
    int weight;
    bool isWinner = false;
    int fibIdx;
};

struct DrawResult
{
    bool success;
    QString msg;
    std::vector<Participant> winners;
};

#endif // PARTICIPANT_H
