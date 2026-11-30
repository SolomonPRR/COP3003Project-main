#include "_8TeamBracketMatch.h"
#include "MatchStandings.h"
#include "CreateTournamentWindow.h"
#include "ui__8TeamBracketMatch.h"
#include "TournamentBridge.h"
#include <QMessageBox>
#include <QString>
#include <algorithm>

_8TeamBracketMatch::_8TeamBracketMatch(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);

	ui.match2Team1B->setReadOnly(true);
	ui.match2Team2B->setReadOnly(true);
	ui.match2Team3B->setReadOnly(true);
	ui.match2Team4B->setReadOnly(true);
	ui.match3Team1B->setReadOnly(true);
	ui.match3Team2B->setReadOnly(true);
	ui.matchWinnerB->setReadOnly(true);
	ui.match2Score1B->setEnabled(false);
	ui.match2Score2B->setEnabled(false);
	ui.match2Score3B->setEnabled(false);
	ui.match2Score4B->setEnabled(false);
	ui.match3Score1B->setEnabled(false);
	ui.match3Score2B->setEnabled(false);

}

_8TeamBracketMatch::~_8TeamBracketMatch()
{}

void _8TeamBracketMatch::setTeams(const std::vector<Team>& teamList)
{
	teams = teamList;
	QList<QComboBox*> boxes = {
	ui.match1Team1B, ui.match1Team2B,
	ui.match1Team3B, ui.match1Team4B,
	ui.match1Team5B, ui.match1Team6B,
	ui.match1Team7B, ui.match1Team8B
	};
	for (QComboBox* box : boxes) {
		box->clear();
		box->addItem("(Select)");
		for (const Team& team : teams) {
			box->addItem(QString::fromStdString(team.getName()));
		}
	}
}
void _8TeamBracketMatch::on_calculate8MatchButton_clicked()
{
	if (tournamentFinished) {
		return;
	}
	// First click: quarterfinals.
	if (!semifinalistReady) {
		int score1 = ui.match1Score1B->value();
		int score2 = ui.match1Score2B->value();
		int score3 = ui.match1Score3B->value();
		int score4 = ui.match1Score4B->value();
		int score5 = ui.match1Score5B->value();
		int score6 = ui.match1Score6B->value();
		int score7 = ui.match1Score7B->value();
		int score8 = ui.match1Score8B->value();
		if (score1 == score2 || score3 == score4 ||
			score5 == score6 || score7 == score8) {
			QMessageBox::warning(
				this, "Tied Match", "Resolve any ties before continuing.");
			return;
		}
		if (ui.match1Team1B->currentIndex() <= 0 ||
			ui.match1Team2B->currentIndex() <= 0 ||
			ui.match1Team3B->currentIndex() <= 0 ||
			ui.match1Team4B->currentIndex() <= 0 ||
			ui.match1Team5B->currentIndex() <= 0 ||
			ui.match1Team6B->currentIndex() <= 0 ||
			ui.match1Team7B->currentIndex() <= 0 ||
			ui.match1Team8B->currentIndex() <= 0) {
			QMessageBox::warning(
				this, "Incomplete Selection", "Select a team for each match.");
			return;
		}
		const std::string name1 = ui.match1Team1B->currentText().toStdString();
		const std::string name2 = ui.match1Team2B->currentText().toStdString();
		const std::string name3 = ui.match1Team3B->currentText().toStdString();
		const std::string name4 = ui.match1Team4B->currentText().toStdString();
		const std::string name5 = ui.match1Team5B->currentText().toStdString();
		const std::string name6 = ui.match1Team6B->currentText().toStdString();
		const std::string name7 = ui.match1Team7B->currentText().toStdString();
		const std::string name8 = ui.match1Team8B->currentText().toStdString();
		if (name1 == name2 || name1 == name3 || name1 == name4 ||
			name1 == name5 || name1 == name6 || name1 == name7 ||
			name1 == name8 ||
			name2 == name3 || name2 == name4 || name2 == name5 ||
			name2 == name6 || name2 == name7 || name2 == name8 ||
			name3 == name4 || name3 == name5 || name3 == name6 ||
			name3 == name7 || name3 == name8 ||
			name4 == name5 || name4 == name6 || name4 == name7 ||
			name4 == name8 ||
			name5 == name6 || name5 == name7 || name5 == name8 ||
			name6 == name7 || name6 == name8 ||
			name7 == name8) {
			QMessageBox::warning(
				this, "Duplicate Teams", "Select eight different teams.");
			return;
		}
		
		matches.clear();
		Team quarterTeam1("");
		Team quarterTeam2("");
		Team quarterTeam3("");
		Team quarterTeam4("");
		Team quarterTeam5("");
		Team quarterTeam6("");
		Team quarterTeam7("");
		Team quarterTeam8("");
		
		
		for (const Team& team : teams) {
			if (team.getName() == name1) {
				quarterTeam1 = team;
			}
			else if (team.getName() == name2) {
				quarterTeam2 = team;
			}
			else if (team.getName() == name3) {
				quarterTeam3 = team;
			}
			else if (team.getName() == name4) {
				quarterTeam4 = team;
			}
			else if (team.getName() == name5) {
				quarterTeam5 = team;
			}
			else if (team.getName() == name6) {
				quarterTeam6 = team;
			}
			else if (team.getName() == name7) {
				quarterTeam7 = team;
			}
			else if (team.getName() == name8) {
				quarterTeam8 = team;
			}
		}
		matches.push_back(Match(quarterTeam1, quarterTeam2));
		matches.push_back(Match(quarterTeam3, quarterTeam4));
		matches.push_back(Match(quarterTeam5, quarterTeam6));
		matches.push_back(Match(quarterTeam7, quarterTeam8));
		
		
		matches[0].addPoints(1, score1);
		matches[0].addPoints(2, score2);
		matches[1].addPoints(1, score3);
		matches[1].addPoints(2, score4);
		matches[2].addPoints(1, score5);
		matches[2].addPoints(2, score6);
		matches[3].addPoints(1, score7);
		matches[3].addPoints(2, score8);
		
		
		const bool firstSaved = TeamStore::recordMatch(matches[0]);
		const bool secondSaved = TeamStore::recordMatch(matches[1]);
		const bool thirdSaved = TeamStore::recordMatch(matches[2]);
		const bool fourthSaved = TeamStore::recordMatch(matches[3]);
		
		if (!firstSaved || !secondSaved || !thirdSaved || !fourthSaved) {
			QMessageBox::critical(
				this, "Save Failed", "Could not update team records in teams.txt.");
		}
		Team semifinalist1 = matches[0].getTeam(1);
		Team semifinalist2 = matches[1].getTeam(1);
		Team semifinalist3 = matches[2].getTeam(1);
		Team semifinalist4 = matches[3].getTeam(1);
		if (matches[0].getResult(1) == "LOSS") {
			semifinalist1 = matches[0].getTeam(2);
		}
		if (matches[1].getResult(1) == "LOSS") {
			semifinalist2 = matches[1].getTeam(2);
		}
		if (matches[2].getResult(1) == "LOSS") {
			semifinalist3 = matches[2].getTeam(2);
		}
		if (matches[3].getResult(1) == "LOSS") {
			semifinalist4 = matches[3].getTeam(2);
		}
		matches.push_back(Match(semifinalist1, semifinalist2));
		matches.push_back(Match(semifinalist3, semifinalist4));
		
		
		ui.match2Team1B->setText(QString::fromStdString(semifinalist1.getName()));
		ui.match2Team2B->setText(QString::fromStdString(semifinalist2.getName()));
		ui.match2Team3B->setText(QString::fromStdString(semifinalist3.getName()));
		ui.match2Team4B->setText(QString::fromStdString(semifinalist4.getName()));
		
		
		ui.match1Score1B->setEnabled(false);
		ui.match1Score2B->setEnabled(false);
		ui.match1Score3B->setEnabled(false);
		ui.match1Score4B->setEnabled(false);
		ui.match1Score5B->setEnabled(false);
		ui.match1Score6B->setEnabled(false);
		ui.match1Score7B->setEnabled(false);
		ui.match1Score8B->setEnabled(false);
		ui.match2Score1B->setEnabled(true);
		ui.match2Score2B->setEnabled(true);
		ui.match2Score3B->setEnabled(true);
		ui.match2Score4B->setEnabled(true);
		
		semifinalistReady = true;
		
		ui.calculate8MatchButton->setText("Calculate Semifinals");
		return;
	}
	// Second click: semifinals.
	if (!finalistsReady) {
		int score1 = ui.match2Score1B->value();
		int score2 = ui.match2Score2B->value();
		int score3 = ui.match2Score3B->value();
		int score4 = ui.match2Score4B->value();
		if (score1 == score2 || score3 == score4) {
			QMessageBox::warning(
				this, "Tied Match", "Resolve any ties before continuing.");
			return;
		}
		
		matches[4].addPoints(1, score1);
		matches[4].addPoints(2, score2);
		matches[5].addPoints(1, score3);
		matches[5].addPoints(2, score4);
		
		const bool firstSaved = TeamStore::recordMatch(matches[4]);
		const bool secondSaved = TeamStore::recordMatch(matches[5]);
		
		if (!firstSaved || !secondSaved) {
			QMessageBox::critical(
				this, "Save Failed", "Could not update team records in teams.txt.");
		}
		Team finalist1 = matches[4].getTeam(1);
		Team finalist2 = matches[5].getTeam(1);
		
		if (matches[4].getResult(1) == "LOSS") {
			finalist1 = matches[4].getTeam(2);
		}
		
		if (matches[5].getResult(1) == "LOSS") {
			finalist2 = matches[5].getTeam(2);
		}
		
		matches.push_back(Match(finalist1, finalist2));
		ui.match3Team1B->setText(QString::fromStdString(finalist1.getName()));
		ui.match3Team2B->setText(QString::fromStdString(finalist2.getName()));
		ui.match2Score1B->setEnabled(false);
		ui.match2Score2B->setEnabled(false);
		ui.match2Score3B->setEnabled(false);
		ui.match2Score4B->setEnabled(false);
		ui.match3Score1B->setEnabled(true);
		ui.match3Score2B->setEnabled(true);
		finalistsReady = true;
		ui.calculate8MatchButton->setText("Calculate Final");
		return;
	}
	
	// Third click: final.
	int finalScore1 = ui.match3Score1B->value();
	int finalScore2 = ui.match3Score2B->value();
	
	if (finalScore1 == finalScore2) {
		QMessageBox::warning(
			this, "Tied Match", "Resolve the tie before continuing.");
		return;
	}
	
	matches[6].addPoints(1, finalScore1);
	matches[6].addPoints(2, finalScore2);
	
	if (!TeamStore::recordMatch(matches[6])) {
		QMessageBox::critical(
			this, "Save Failed", "Could not update team records in teams.txt.");
	}
	
	Team winner = matches[6].getTeam(1);
	if (matches[6].getResult(1) == "LOSS") {
		winner = matches[6].getTeam(2);
	}
	ui.matchWinnerB->setText(QString::fromStdString(winner.getName()));
	ui.match3Score1B->setEnabled(false);
	ui.match3Score2B->setEnabled(false);
	tournamentFinished = true;
	ui.calculate8MatchButton->setText("Tournament Complete");
	ui.calculate8MatchButton->setEnabled(false);
}


void _8TeamBracketMatch::on_result8Button_clicked()
{
	if (!tournamentFinished) {
		QMessageBox::warning(
			this, "Tournament Incomplete", "Finish the tournament first.");
		return;
	}
	QString results = "8-TEAM TOURNAMENT RESULTS\n\n";
		for (int i = 0; i < 7; i++) {
			if (i == 6) {
				results += "FINAL\n";
			}
			else {
				results += "Team results " 
					+ QString::number(i + 1) + " \n";
			}
			results += QString::fromStdString(
				matches[i].getTeam(1).getName());

			results += " : " + QString::number(
				matches[i].getScore(1)) + "\n ";

			results += QString::fromStdString(
				matches[i].getTeam(2).getName());

			results += " : " + QString::number(
				matches[i].getScore(2)) + " \n";
		}


	Team winner = matches[6].getTeam(1);
	if (matches[6].getResult(1) == "LOSS") {
		winner = matches[6].getTeam(2);
	}
	results += "Winner: "
		+ QString::fromStdString(winner.getName());
	
	auto* window = new MatchStandings(this);
	
	window->setResults(results);
	window->setAttribute(Qt::WA_DeleteOnClose);
	window->setWindowModality(Qt::ApplicationModal); // blocks interaction with the main window until closed.
	window->show();
}


