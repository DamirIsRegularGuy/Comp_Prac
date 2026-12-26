#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "DrawArea.h"


MainWindow* mainWindow = nullptr;

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
      xmin(-8.),
      xmax(8.),
      ui(new Ui::MainWindow)
{
    mainWindow = this;
    ui->setupUi(this);
    xmin=ui->drawArea->xmin;
    ui->xmin->setText(QString::number(xmin));
    xmax=ui->drawArea->xmax;
    ui->xmax->setText(QString::number(xmax));


}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_xmin_editingFinished()
{
    bool ok;
    double x = ui->xmin->text().toDouble(&ok);
    if (ok) xmin = x;
}

void MainWindow::on_xmax_editingFinished()
{
    bool ok;
    double x = ui->xmax->text().toDouble(&ok);
    if (ok) xmax = x;
}

void MainWindow::on_drawButton_clicked()
{
    ui->drawArea->onDraw();
}

void MainWindow::on_clearButton_clicked()
{
     ui->drawArea->onClear();
}
