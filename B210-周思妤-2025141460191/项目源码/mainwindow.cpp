#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTextCodec>
#include <QRandomGenerator>
#include <QFont>
#include <QtMath>
#include <QApplication>
#include <QFileDialog>
#include <QFile>
#include <QDateTime>
#include <QSet>
#include <random>
const double GOLD_ANGLE = M_PI * (3 - std::sqrt(5));
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    std::random_device rd;
    m_randGen.seed(rd());
    m_rollTimer.setInterval(30);
    connect(&m_rollTimer, &QTimer::timeout, this, &MainWindow::onRollTick);
    m_playerCheer.setMedia(QUrl::fromLocalFile(R"(C:\Users\lenovo\Documents\d33\cheer.wav)"));
    connect(ui->tableWidget, &QTableWidget::itemChanged, this, &MainWindow::onTableItemChanged);
}
MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::rebuildFibIndex()
{
    for (int i = 0; i < m_partList.size(); ++i)
    {
        m_partList[i].fibIdx = i;
    }
}
void MainWindow::onRollTick()
{
    m_rotY += 6.0;
    m_rotX += 2.5;
    m_rotZ += 1.2;
    std::uniform_real_distribution<double> perturb(-0.4, 0.4);
    m_rotX += perturb(m_randGen);
    m_rotY += perturb(m_randGen);
    m_rotZ += perturb(m_randGen);
    if (m_rotX >= 360) m_rotX -= 360;
    if (m_rotY >= 360) m_rotY -= 360;
    if (m_rotZ >= 360) m_rotZ -= 360;
    update();
    if (m_partList.empty()) return;
    int idx = QRandomGenerator::global()->bounded((int)m_partList.size());
    ui->labShow->setText(m_partList[idx].name);
}
void MainWindow::paintEvent(QPaintEvent *event)
{
    QMainWindow::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int drawW = width();
    int drawH = height();
    int offsetX = 0;
    if (!m_isFullScreenMode)
        offsetX = 360, drawW -= 360;
    QRect drawRect(offsetX, 0, drawW, drawH);
    if (!m_bgImagePath.isEmpty())
    {
        QPixmap bgPix(m_bgImagePath);
        painter.drawPixmap(drawRect, bgPix.scaled(drawRect.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }
    else
    {
        painter.fillRect(drawRect, QColor(8, 12, 55));
    }
    int cx = offsetX + drawW / 2;
    int cy = drawH / 2;
    int sphereR = qMin(drawW, drawH) / 2 - 45;
    int total = m_partList.size();
    if (total == 0) return;
    double rx = qDegreesToRadians(m_rotX);
    double ry = qDegreesToRadians(m_rotY);
    double rz = qDegreesToRadians(m_rotZ);
    for (int i = 0; i < total; i++)
    {
        auto& p = m_partList[i];
        int n = p.fibIdx;
        double y = 1.0 - 2.0 * (n + 0.5) / total;
        double r = std::sqrt(1.0 - y * y);
        double theta = n * GOLD_ANGLE;
        double x3d = std::cos(theta) * r;
        double z3d = std::sin(theta) * r;
        double x1 = x3d * std::cos(ry) - z3d * std::sin(ry);
        double z1 = x3d * std::sin(ry) + z3d * std::cos(ry);
        double y1 = y * std::cos(rx) - z1 * std::sin(rx);
        double z2 = y * std::sin(rx) + z1 * std::cos(rx);
        double x2 = x1 * std::cos(rz) - y1 * std::sin(rz);
        double y2 = x1 * std::sin(rz) + y1 * std::cos(rz);
        double perspFactor = 0.55 + (z2 + 1.0) / 2.0 * 0.45;
        int baseFontSize = qMax(7, int(11 * perspFactor));
        int drawFontSize = baseFontSize;
        QColor textColor(Qt::white);
        if (z2 < -0.15)
            textColor.setAlpha(65);
        if (p.isWinner)
        {
            drawFontSize = 36;
            textColor = Qt::yellow;
        }
        QFont font("Microsoft YaHei", drawFontSize);
        if (p.isWinner) font.setBold(true);
        painter.setFont(font);
        int px = cx + x2 * sphereR;
        int py = cy + y2 * sphereR;
        if (p.isWinner)
        {
            painter.setPen(Qt::black);
            painter.drawText(px - 1, py - 1, p.name);
            painter.drawText(px + 1, py - 1, p.name);
            painter.drawText(px - 1, py + 1, p.name);
            painter.drawText(px + 1, py + 1, p.name);
        }
        painter.setPen(textColor);
        painter.drawText(px, py, p.name);
    }
    if (m_isRolling)
    {
        painter.setFont(QFont("Microsoft YaHei", 38, QFont::Bold));
        painter.setPen(Qt::yellow);
        painter.drawText(cx - 180, cy - sphereR - 10, "高速滚动抽奖中");
    }
}
void MainWindow::on_btnFullScreen_clicked()
{
    if (m_isFullScreenMode)
    {
        showNormal();
        ui->centralwidget->setVisible(true);
        m_isFullScreenMode = false;
    }
    else
    {
        ui->centralwidget->setVisible(false);
        showFullScreen();
        m_isFullScreenMode = true;
    }
    update();
}
void MainWindow::on_btnStart_clicked()
{
    if (m_partList.empty()) return;
    for (auto& p : m_partList)
        p.isWinner = false;
    m_isRolling = true;
    m_allWinners.clear();
    ui->btnStart->setEnabled(false);
    ui->btnStop->setEnabled(true);
    m_rollTimer.start();
    // ========= 已删除滚动音效播放代码，开始抽奖无声音 =========
}
void MainWindow::on_btnStop_clicked()
{
    if (!m_isRolling) return;
    m_isRolling = false;
    m_rollTimer.stop();
    // ========= 移除滚动音效停止代码 =========
    m_drawMgr.setDrawCount(ui->spinCount->value());
    m_drawMgr.setAllowRepeat(ui->checkRepeat->isChecked());
    m_drawMgr.setUseWeight(ui->checkWeight->isChecked());
    DrawResult res = m_drawMgr.draw();
    if (!res.success)
    {
        ui->labShow->setText(res.msg);
        return;
    }
    // 停止抽奖、出中奖名单时播放 cheer.wav
    if (m_soundOn)
    {
        m_playerCheer.setPosition(0);
        m_playerCheer.play();
    }
    m_allWinners = res.winners;
    ui->listResult->clear();
    QString showStr;
    QSet<int> winnerIdSet;
    for (auto& winObj : m_allWinners)
    {
        winnerIdSet.insert(winObj.id);
        ui->listResult->addItem(winObj.name);
        showStr += winObj.name + "  ";
    }
    for (auto& p : m_partList)
    {
        p.isWinner = winnerIdSet.contains(p.id);
    }
    ui->labShow->setText(showStr);
    ui->btnStart->setEnabled(true);
    ui->btnStop->setEnabled(false);
    refreshTable();
    update();
    QApplication::processEvents();
    update();
}
void MainWindow::on_btnReset_clicked()
{
    for (auto& p : m_partList)
        p.isWinner = false;
    m_drawMgr.resetAllStatus();
    m_allWinners.clear();
    refreshTable();
    ui->listResult->clear();
    ui->labShow->setText("点击开始抽奖");
    m_isRolling = false;
    m_rollTimer.stop();
    // 重置时停止中奖音效
    m_playerCheer.stop();
    m_winNames.clear();
    m_rotX = m_rotY = m_rotZ = 0.0;
    update();
    ui->btnStart->setEnabled(true);
    ui->btnStop->setEnabled(false);
}
void MainWindow::syncDataToManager()
{
    m_drawMgr.loadParticipants(m_partList);
}
void MainWindow::refreshTable()
{
    disconnect(ui->tableWidget, &QTableWidget::itemChanged, this, &MainWindow::onTableItemChanged);
    ui->tableWidget->setColumnCount(3);
    QStringList headers{"ID", "姓名", "权重"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->setRowCount(m_partList.size());
    for (int i = 0; i < (int)m_partList.size(); ++i)
    {
        auto& p = m_partList[i];
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(p.id)));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(p.name));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(p.weight)));
    }
    connect(ui->tableWidget, &QTableWidget::itemChanged, this, &MainWindow::onTableItemChanged);
}
void MainWindow::onTableItemChanged(QTableWidgetItem *item)
{
    int row = item->row();
    int col = item->column();
    if (row < 0 || row >= (int)m_partList.size()) return;
    QString txt = item->text();
    switch (col)
    {
    case 0:
    {
        bool ok;
        int id = txt.toInt(&ok);
        if(ok) m_partList[row].id = id;
        break;
    }
    case 1:
        m_partList[row].name = txt;
        break;
    case 2:
    {
        bool ok;
        int w = txt.toInt(&ok);
        m_partList[row].weight = (ok && w > 0) ? w : 1;
        break;
    }
    }
    syncDataToManager();
}
void MainWindow::on_btnImport_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "导入名单", "", "Text(*.txt *.csv)");
    if (path.isEmpty()) return;
    parseFile(path);
}
QString MainWindow::autoReadFileWithCodec(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return "";
    QByteArray raw = file.readAll();
    file.close();
    if (raw.startsWith("\xEF\xBB\xBF")) raw.remove(0, 3);
    QString utf8 = QString::fromUtf8(raw);
    if (utf8.contains(QChar(0xFFFD)))
        return QTextCodec::codecForName("GBK")->toUnicode(raw);
    return utf8;
}
bool MainWindow::parseFile(const QString &path)
{
    QString content = autoReadFileWithCodec(path);
    QStringList lines = content.split("\n", Qt::SkipEmptyParts);
    m_partList.clear();
    int autoId = 1;
    for (auto& line : lines)
    {
        QString trimLine = line.trimmed();
        if (trimLine.isEmpty()) continue;
        QStringList parts = trimLine.split(',', Qt::SkipEmptyParts);
        if(parts.size() < 2) continue;
        Participant p;
        p.isWinner = false;
        if (parts.size() == 3)
        {
            bool idOk;
            p.id = parts[0].toInt(&idOk);
            if (!idOk) p.id = autoId++;
            else autoId = p.id + 1;
            p.name = parts[1];
            bool wOk;
            int w = parts[2].toInt(&wOk);
            p.weight = (wOk && w>0) ? w : 1;
        }
        else if (parts.size() == 2)
        {
            p.id = autoId++;
            p.name = parts[0];
            bool wOk;
            int w = parts[1].toInt(&wOk);
            p.weight = (wOk && w>0) ? w : 1;
        }
        m_partList.push_back(p);
    }
    rebuildFibIndex();
    syncDataToManager();
    refreshTable();
    update();
    return true;
}
void MainWindow::on_btnBgImage_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择背景图", "", "Image(*.png *.jpg *.jpeg)");
    if (!path.isEmpty())
    {
        m_bgImagePath = path;
        update();
    }
}
void MainWindow::on_btnAddRow_clicked()
{
    Participant p;
    p.id = m_partList.empty() ? 1 : m_partList.back().id + 1;
    p.weight = 1;
    p.isWinner = false;
    p.name = "新增人员";
    m_partList.push_back(p);
    rebuildFibIndex();
    syncDataToManager();
    refreshTable();
    update();
}
void MainWindow::on_btnDelRow_clicked()
{
    int row = ui->tableWidget->currentRow();
    if (row >= 0 && row < (int)m_partList.size())
    {
        m_partList.erase(m_partList.begin() + row);
        rebuildFibIndex();
        syncDataToManager();
        refreshTable();
        update();
    }
}
void MainWindow::on_btnSaveList_clicked()
{
    QString path = QFileDialog::getSaveFileName(this, "保存名单", "list.csv", "csv(*.csv)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return;
    for (auto& p : m_partList)
    {
        f.write(QString("%1,%2,%3\n")
                 .arg(p.id).arg(p.name).arg(p.weight).toUtf8());
    }
    f.close();
}
void MainWindow::on_btnExportResult_clicked()
{
    if (ui->listResult->count() == 0) return;
    QString path = QFileDialog::getSaveFileName(this, "导出中奖记录", "winner.txt", "txt(*.txt)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return;
    f.write(QString("导出时间：%1\n\n").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")).toUtf8());
    for (int i = 0; i < ui->listResult->count(); i++)
    {
        f.write(QString("%1. %2\n").arg(i+1).arg(ui->listResult->item(i)->text()).toUtf8());
    }
    f.close();
}
