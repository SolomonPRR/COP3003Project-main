Team Members: 
   ৹ Sergio Beristain
   ৹ Dylan Rodman 
   ৹ Martha Lucrecio

Project: A Tournament Scoreboard in C++

Operating System: Windows 11 
Compiled in Microsoft Visual Studio

The program is complete. 

Libraries include: 
   <iostream>,  <iomanip>, <string>, <vector>, <utility>, <stdexcept>, <sstream>, <cmath>

GUI Libraries:
   <QMainWindow>, <QCoreApplication>, <QFile>, 

Build/Run steps: 
    1.  Open the project on GitHub named Tournament Scoreboard.cpp
    2.  Set classes and needed headers(Libraries)
    3.  Build of your classes and set up what info is needed. 
    4.  Run the program and debug
    5.  Now that the GUI is implemented, run the GUI program.
    6. You will be met with 3 buttons, Create Tournament, View Teams, and Exit Program
    7. In clicking Viewing teams you will be met with all teams that have been implemented in all tournaments, regardless if you  deleted them in a match or not, if you haven't implemented any teams then you will be met by a message that no teams are saved.
    8. After clicking ok, click on the "Create Tournament" button
    7. After clicking you would be taken to another window, Tournamnet Settings, in which you select a button to choose quantity of teams, and you can add all of teams names you need, make sure it's not the same name as it will not let you do that. 
    7.If you would like to delete a team, click on the team you want deleted and click the delete, so far through our code you can not delete the team from the txt file only the Tournamnet Teams window, this could be see after the matches in the view teams and going back and clicking new match, old teams are there to be seen.  
    8. Coninuimg on from Tournamnet settings, once you have added at least 4 teams click the tournament size and click match and you should be guided to another window, implement the points earned, and click calculate match and it should forward the teams with highest points, and do it again for the next round
    9. After the Winner has been decided, click results page and you should be guided into another window and it should follow the rest of the teams and winner. 
   10. You have now completed our program. 
   11. Enjoy have a fun tournamnet with friends. 



3 classes set up: Team, Match, and Tournament

Team Class: 
   Currently sets up the name of the team and the number of Win/Loss ratio
    Each team is set to 0 for all values.

Match Class: 
    Will set up the match between 2 teams, comparing the final scores and finalizing the outcome of the match.
    With said outcome, the team will store and comapre scores

Tournament class:
   I would say this is one of the most important classes in our current code. As we start finishing our classes set up, this class over all wraps everthing together with our GUI and main c++ code. 
   
   

GUI: 
The GUI: Complete

The GUI provides the general flow of the program, allowing users to add team names, input points, and calculate the standings for their tournament. 

As of 11/30
We use our main classes to implement the teams successfully, all 3 task have been completed, 
   - Add  teams 
   - Created and Started a Match of 4 teams
   - We are now able to delete teams and compare points between 2 teams

Through the GUI users can complete a tournament with 4 or 8 teams. 
Team names are unlimited but the number to compete remains. 
Users can compare scores between 2 teams and continue tournemnts with the higest earning team. 


Documentation of help includes external videos, Qt documentation and example uses of Qt with Ai help for learning processes only. 

   
   
