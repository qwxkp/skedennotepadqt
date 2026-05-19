#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QShortcut>
#include <QStatusBar>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setCentralWidget(ui->textEdit);
    ui->textEdit->setFontPointSize(9);


    QLabel *encodinglabel = new QLabel("UTF-8", this);
    QLabel *charcount = new QLabel("0 символів", this);
    QLabel *cursorposition = new QLabel("Лін. 1 Стов.1", this);
    encodinglabel->setContentsMargins(10, 0, 10, 0);
    charcount->setContentsMargins(10, 0, 10, 0);
    cursorposition->setContentsMargins(10, 0, 10, 0);
    statusBar()->addWidget(encodinglabel);
    statusBar()->addPermanentWidget(encodinglabel);
    statusBar()->addWidget(charcount);
    statusBar()->addPermanentWidget(charcount);
    statusBar()->addWidget(cursorposition);
    statusBar()->addPermanentWidget(cursorposition);

    QShortcut *shortcutopen = new QShortcut(QKeySequence("Ctrl+O"), this);
    QShortcut *shortcutsave = new QShortcut(QKeySequence("Ctrl+S"), this);
    QShortcut *makesmaller = new QShortcut(QKeySequence("Ctrl+-"), this);
    QShortcut *makebigger = new QShortcut(QKeySequence("Ctrl+="), this);


    connect(ui->action, &QAction::triggered, this, &MainWindow::openFile);
    connect(ui->action_2, &QAction::triggered, this, &MainWindow::saveFile);
    connect(ui->action_3, &QAction::triggered, this, [=](){
        QMessageBox msg;
        msg.setText("мій блокнот на Qt");
        msg.setInformativeText("нічого особливого");
        msg.setIcon(QMessageBox::Information);
        msg.setDefaultButton(QMessageBox::Ok);
        msg.exec();
    });
    connect(shortcutopen, &QShortcut::activated, this, &MainWindow::openFile);
    connect(shortcutsave, &QShortcut::activated, this, &MainWindow::saveFile);
    connect(makesmaller, &QShortcut::activated, this, [=](){
        qreal size = ui->textEdit->fontPointSize() - 4;
        qDebug()<<size;
        ui->textEdit->setFontPointSize(size);
    });
    connect(makebigger, &QShortcut::activated, this, [=](){
        qreal size = ui->textEdit->fontPointSize() + 4;
        qDebug()<<size;
        ui->textEdit->setFontPointSize(size);
    });
    connect(ui->textEdit, &QTextEdit::cursorPositionChanged, this, [=](){
        QTextCursor cursor = ui->textEdit->textCursor();
        int line = cursor.blockNumber();
        int col = cursor.columnNumber();
        cursorposition->setText("Лін. "+QString::number(line+1)+" Стов. "+QString::number(col+1));
    });
    connect(ui->textEdit, &QTextEdit::textChanged, this, [=](){
        QString text = ui->textEdit->toPlainText();
        int count = text.length();
        charcount->setText(QString::number(count)+" символів");
    });
}

void MainWindow::openFile(){
    qDebug("open");
    QString path = QFileDialog::getOpenFileName(this, tr("Open File"), "text.txt", tr("Text Files (*.txt)"));
    QString a = "";
    QFile file(path);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream in(&file);
    a = in.readAll();
    qDebug()<<a;
    ui->textEdit->setText(a);
};

void MainWindow::saveFile(){
    qDebug("save");
    QString path = QFileDialog::getSaveFileName(this, tr("Save File"), "text.txt", tr("Text Files (*.txt)"));
    QString a = ui->textEdit->toPlainText();
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;
    QTextStream out(&file);
    out<<a;
    qDebug()<<a;
};


MainWindow::~MainWindow()
{
    delete ui;
}
