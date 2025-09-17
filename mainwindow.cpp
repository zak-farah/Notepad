#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
  #include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Notepad - Qt C++");

    // Menu actions
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::newFile);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::openFile);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveFile);
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::exitApp);
    connect(ui->textEdit, &QTextEdit::textChanged, this, &MainWindow::updateWordCount);
    statusBar()->showMessage("Ready");

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::newFile()
{
    currentFile.clear();
    ui->textEdit->setText("");
}

void MainWindow::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open File");
    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file: " + file.errorString());
        return;
    }

    currentFile = fileName;
    setWindowTitle(fileName);

    QTextStream in(&file);
    ui->textEdit->setText(in.readAll());
    file.close();
}

void MainWindow::saveFile()
{
    QString fileName;
    if (currentFile.isEmpty()) {
        fileName = QFileDialog::getSaveFileName(this, "Save File");
        currentFile = fileName;
    } else {
        fileName = currentFile;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "Error", "Cannot save file: " + file.errorString());
        return;
    }

    QTextStream out(&file);
    out << ui->textEdit->toPlainText();
    file.close();
    setWindowTitle(fileName);
}

void MainWindow::exitApp()
{
    QApplication::quit();
}

void MainWindow::updateWordCount()
{
    QString text = ui->textEdit->toPlainText();

    // Count words by splitting on whitespace
    int wordCount = text.split(QRegularExpression("(\\s|\\n|\\r)+"), Qt::SkipEmptyParts).count();

    // Count characters
    int charCount = text.length();

    // Show in status bar
    statusBar()->showMessage(QString("Words: %1 | Characters: %2").arg(wordCount).arg(charCount));
}
