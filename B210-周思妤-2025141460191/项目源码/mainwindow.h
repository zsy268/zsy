#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTimer>
#include <QMediaPlayer>
#include <QFileDialog>
#include <QTableWidgetItem>
#include <QDateTime>
#include <QPainter>
#include <QSet>
#include <vector>
#include <random>
#include <cmath>
#include "DrawManager.h"
#include "Participant.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void paintEvent(QPaintEvent *event) override;
private slots:
    void on_btnStart_clicked();
    void on_btnStop_clicked();
    void on_btnReset_clicked();
    void on_btnImport_clicked();
    void on_btnSaveList_clicked();
    void on_btnExportResult_clicked();
    void on_btnFullScreen_clicked();
    void on_btnAddRow_clicked();
    void on_btnDelRow_clicked();
    void on_btnBgImage_clicked();
    void onRollTick();
    void onTableItemChanged(QTableWidgetItem* item);
private:
    Ui::MainWindow *ui;
    DrawManager m_drawMgr;
    QTimer m_rollTimer;
    std::mt19937 m_randGen;
    // 已删除滚动播放器 QMediaPlayer m_playerRoll;
    QMediaPlayer m_playerCheer; // 仅保留中奖音效播放器
    bool m_isRolling = false;
    bool m_soundOn = true;
    double m_rotX = 0.0;
    double m_rotY = 0.0;
    double m_rotZ = 0.0;
    QString m_bgImagePath;
    bool m_isFullScreenMode = false;
    std::vector<Participant> m_partList;
    QSet<QString> m_winNames;
    std::vector<Participant> m_allWinners;
    void rebuildFibIndex();
    void refreshTable();
    void syncDataToManager();
    bool parseFile(const QString& path);
    QString autoReadFileWithCodec(const QString& path);
    const double GOLD_ANGLE = M_PI * (3.0 - std::sqrt(5.0));
};
#endif // MAINWINDOW_H
