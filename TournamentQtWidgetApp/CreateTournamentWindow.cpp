 #include "CreateTournamentWindow.h"
#include "TournamentBridge.h"
#include "_4TeamBracketMatch.h"
#include "_8TeamBracketMatch.h"
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>

CreateTournamentWindow::CreateTournamentWindow(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
	for (const Team& team : TeamStore::getTeams()) {
		tournament.addTeam(team.getName());
		ui.teamListSetup->addItem(QString::fromStdString(team.getName()));
	}
}

CreateTournamentWindow::~CreateTournamentWindow()
{}

void CreateTournamentWindow::on_size4TournamentButton_clicked()
{
	selectedTeamSize = 4;
	ui.lineEdit->setFocus();

}

void CreateTournamentWindow::on_size8TournamentButton_clicked()
{
	selectedTeamSize = 8;
	ui.lineEdit->setFocus();

}

void CreateTournamentWindow::on_addTeamButton_clicked()
{
			QString name = ui.lineEdit->text().trimmed();

	bool added = tournament.addTeam(name.toStdString());

	if (added)
	{
		if (TeamStore::addTeam(name.toStdString()) && !TeamStore::save()) {
			QMessageBox::critical(this, "Save Failed",
				"The team was added for this session, but could not be saved to teams.txt.");
		}
		ui.teamListSetup->addItem(name);
		ui.lineEdit->clear();
		ui.lineEdit->setToolTip("");
	}

	else
	{
		ui.lineEdit->setToolTip(
			"Enter a team name that is not already used."
		);
		ui.lineEdit->selectAll();
	}

	ui.lineEdit->setFocus();

}

void CreateTournamentWindow::on_deleteTeamButton_clicked()
{
	// Deletes a team from the list widget in the tournament setup (Deletes from Team vector as well).
	int row = ui.teamListSetup->currentRow();
	if (row == -1) {
		QMessageBox::warning(this, "Invalid Selection", "Please select a team to delete.");

		return;
	}

	const std::string teamName = ui.teamListSetup->item(row)->text().toStdString();
	if (!TeamStore::removeTeam(teamName)) {
		QMessageBox::critical(this, "Delete Failed",
			"Could not remove the team from teams.txt. The team is still available.");
		return;
	}

	tournament.removeTeam(teamName);
	delete ui.teamListSetup->takeItem(row);
}


void CreateTournamentWindow::on_restartSetupButton_clicked()
{
	// Resets the tournament setup, clearing the list widget and Team vector of any data.

	tournament.clearTeams();

	ui.teamListSetup->clear();
	ui.addTeamButton->setFocus();

}

void CreateTournamentWindow::on_startMatchButton_clicked()
{
	const auto& teams = tournament.getTeams();

	if (teams.size() < static_cast<std::size_t>(selectedTeamSize)) {
		QMessageBox::warning(
			this,
			"Not Enough Teams",
			QString("Please add at least %1 teams to start the match.")
			.arg(selectedTeamSize));
		return;
	}

	QMainWindow* window = nullptr;

	if (selectedTeamSize == 8) {
		auto* bracket = new _8TeamBracketMatch(this);
		bracket->setTeams(teams);
		window = bracket;
	}
	else {
		auto* bracket = new _4TeamBracketMatch(this);
		bracket->setTeams(teams);
		window = bracket;
	}

	window->setAttribute(Qt::WA_DeleteOnClose);
	window->setWindowModality(Qt::ApplicationModal);
	window->show();

}