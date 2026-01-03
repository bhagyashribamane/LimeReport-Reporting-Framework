#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"
#include <lrreportengine.h>
#include <lrpreviewreportwidget.h>
#include<QPixmap>
#include<QDate>
#include<QFile>
#include<QDateEdit>
#include<QDateTime>
#include<QFileDialog>
#include<QMessageBox>
#include<QSqlQueryModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    db=new DatabaseManager;
    QPixmap pix("D:/Qt Project/Images/logo.png");
    ui->logo->setPixmap(pix.scaled(80,80,Qt::KeepAspectRatio));
    ui->dateEdit->setDate(QDate::currentDate());


    connect(ui->profile_btn, &QPushButton::clicked,this,&MainWindow::onAddProfile);
    connect(ui->submit,&QPushButton::clicked,this,&MainWindow::onSubmit_clicked);
    connect(ui->report,&QPushButton::clicked,this,&MainWindow::onReportGenrator);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onSubmit_clicked()
{

    QString id=ui->empid->text();
    QString name =ui->empname->text();
    QString designation=ui->deisgnation->text();
    QDate JoiningDate=ui->dateEdit->date();

    if(id.isEmpty() || name.isEmpty()){
        QMessageBox::critical(this, "Empty", " Please ,Enter Employee ID And Name");
        return;
    }
    if(designation.isEmpty() ){
        QMessageBox::critical(this, "Empty", " Please ,Enter Employee Department And Designation");
        return;
    }
    if(ProfileImage.isEmpty()){
        QMessageBox::critical(this,"Image","Please select profile image first");
        return;
    }
    if(db->insertData(ProfileImage,id,name,designation,JoiningDate)){
        QMessageBox::information(this, "Success", "Employee saved successfully");
    } else {
        QMessageBox::critical(this, "Error", "Failed to insert employee");
    }

}

void MainWindow::onAddProfile()
{
 QString profile=QFileDialog::getOpenFileName(this,"Select Profile Images",QString(),"Image Files(*.png ,*.jpg,*.jpeg,*bmp);;All Files(*)");
    if(profile.isEmpty()){
        QMessageBox::critical(this,"add  profile","please add the profile image");
        return;
    }

    QPixmap pix(profile);
    if(pix.isNull()){
        QMessageBox::warning(this,"Error","Select the profile image");
        return;
    }
    pix=pix.scaled(ui->profile->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
    ui->profile->setPixmap(pix);

    QFile file(profile);
    file.open(QIODevice::ReadOnly);
    ProfileImage=file.readAll();
    file.close();

}

void MainWindow::onReportGenrator()
{
    LimeReport::ReportEngine report;
    QSqlQueryModel *model=new QSqlQueryModel(this);
    model->setQuery("select EmpId , ProfileImage , EmpName, Designation, JoiningDate from EmpInfo");
    report.loadFromFile("D:/Reports/EmployeeData.lrxml");
    if (model->rowCount() == 0) {
        QMessageBox::warning(this, "No Data", "Table has no records.");
        return;
    }
    report.dataManager()->addModel("employeemodel", model , true);
    report.designReport();
    report.previewReport();


}
