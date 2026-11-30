#include "TournamentQtWidgetApp.h"
#include "CreateTournamentWindow.h"
#include "TournamentBridge.h"
#include <QApplication>
#include <QCloseEvent>
#include <QMessageBox>
#include <QPushButton>
#include <QStringList>

TournamentQtWidgetApp::TournamentQtWidgetApp(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    auto* viewTeamsButton = new QPushButton("View Teams", ui.centralWidget);
    viewTeamsButton->setGeometry(310, 120, 151, 31);
    ui.exitButton->move(310, 160);
    connect(viewTeamsButton, &QPushButton::clicked,
        this, &TournamentQtWidgetApp::on_viewTeamsButton_clicked);
}

TournamentQtWidgetApp::~TournamentQtWidgetApp()
{}

void TournamentQtWidgetApp::on_createTournamentButton_clicked()
{
    auto* window = new CreateTournamentWindow(this);

    window->setAttribute(Qt::WA_DeleteOnClose);
    window->show();
} 

void TournamentQtWidgetApp::on_viewTeamsButton_clicked()
{
	QStringList rows;
	for (const Team& team : TeamStore::getTeams()) {
		rows << QString("%1 - Wins: %2, Losses: %3")
			.arg(QString::fromStdString(team.getName()))
			.arg(team.getWins())
			.arg(team.getLosses());
	}

	const QString message = rows.isEmpty()
		? "No teams have been saved yet. Add teams from Create Tournament."
		: rows.join('\n');
	QMessageBox::information(this, "Saved Teams", message);
}

void TournamentQtWidgetApp::on_exitButton_clicked()
{
	if (!TeamStore::save()) {
		QMessageBox::critical(this, "Save Failed",
			"Could not save teams.txt. Check that the application folder is writable.");
		return;
	}
	QApplication::quit();
}

void TournamentQtWidgetApp::closeEvent(QCloseEvent* event)
{
	if (!TeamStore::save()) {
		QMessageBox::critical(this, "Save Failed",
			"Could not save teams.txt. Check that the application folder is writable.");
		event->ignore();
		return;
	}
	QMainWindow::closeEvent(event);
}