#pragma once

#include <QMainWindow>
#include "TournamentBridge.h"

class TournamentBracketWindow : public QMainWindow
{
public:
	explicit TournamentBracketWindow(QWidget* parent = nullptr)
		: QMainWindow(parent) {}

	~TournamentBracketWindow() override = default;

	virtual void setTeams(const std::vector<Team>& teamList) = 0;
};
