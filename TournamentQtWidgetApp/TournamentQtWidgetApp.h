#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_TournamentQtWidgetApp.h"

class TournamentQtWidgetApp : public QMainWindow
{
    Q_OBJECT

public:
    TournamentQtWidgetApp(QWidget *parent = nullptr);
    ~TournamentQtWidgetApp();

private:
    Ui::TournamentQtWidgetAppClass ui;
// Responds to events from the UI and declares the functions
private slots:
	void on_createTournamentButton_clicked();
	void on_viewTeamsButton_clicked();
	void on_exitButton_clicked();

protected:
	void closeEvent(QCloseEvent* event) override;
};

