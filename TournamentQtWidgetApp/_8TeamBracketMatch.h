#pragma once

#include <QMainWindow>
#include "ui__8TeamBracketMatch.h"
#include "TournamentBridge.h"
#include <vector>

class _8TeamBracketMatch : public QMainWindow
{
	Q_OBJECT

public:
	_8TeamBracketMatch(QWidget *parent = nullptr);
	~_8TeamBracketMatch();

	void setTeams(const std::vector<Team>& teamList);


private:
	Ui::_8TeamBracketMatchClass ui;

	std::vector<Team> teams;
	std::vector<Match> matches;

	bool semifinalistReady = false;
	bool finalistsReady = false;
	bool tournamentFinished = false;

// Responds to events from the UI and declares the functions
private slots:
	void on_calculate8MatchButton_clicked();
	void on_result8Button_clicked();
};

