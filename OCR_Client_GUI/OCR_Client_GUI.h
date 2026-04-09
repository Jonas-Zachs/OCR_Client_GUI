#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_OCR_Client_GUI.h"

class OCR_Client_GUI : public QMainWindow
{
    Q_OBJECT

public:
    OCR_Client_GUI(QWidget *parent = nullptr);
    ~OCR_Client_GUI();

private:
    Ui::OCR_Client_GUIClass ui;

private slots:
    void on_openButton_clicked();       // Opens file dialog to select an image
    void on_extractTextButton_clicked();// Sends image to OCR server
};