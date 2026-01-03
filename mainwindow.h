#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "databasemanager.h"
#include "lrreportengine.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
public slots:
    void onSubmit_clicked();
    void onAddProfile();
    void onReportGenrator();

private:
    Ui::MainWindow *ui;
    DatabaseManager *db;
    QByteArray ProfileImage;
    LimeReport::ReportEngine *report=NULL;
};
#endif // MAINWINDOW_H
