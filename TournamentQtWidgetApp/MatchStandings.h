#pragma once

#include <QMainWindow>
#include "ui_MatchStandings.h"

class MatchStandings : public QMainWindow
{
	Q_OBJECT

public:
	MatchStandings(QWidget *parent = nullptr);
	~MatchStandings();
	void setResults(const QString& results);

private:
	Ui::MatchStandingsClass ui;
// Responds to events from the UI and declares the functions
private slots:
	void on_newMatchButton_clicked();
	void on_return2MenuButton_clicked();
};

