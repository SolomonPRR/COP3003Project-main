#pragma once

#include "TournamentBracketWindow.h"
#include "ui__8TeamBracketMatch.h"

class _8TeamBracketMatch : public TournamentBracketWindow
{
	Q_OBJECT

public:
	_8TeamBracketMatch(QWidget *parent = nullptr);

	void setTeams(const std::vector<Team>& teamList) override;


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

