 #include <iostream>
#include <cstdlib>     
#include <ctime>       
using namespace std;


enum enGameChoice { stone = 1, paper = 2, scissors = 3 };


enum enWinner { player1 = 1, computer = 2, draw = 3 };


struct stRoundInfo
{
    short roundNumber = 0;
    enGameChoice player1Choice;
    enGameChoice computerChoice;
    enWinner winner;
    string winnerName;
};
struct stGameResults
{
    short gameRounds = 0;
    short player1WinTimes = 0;
    short computerWinTimes = 0;
    short drawTimes = 0;
    enWinner gameWinner;
    string winnerName = "";
};
int numbertheGames()
{
    int numberGames;
    do
    {
        cout << " How many rounds 1 to 10 " << endl;
        cin >> numberGames;

    } while (numberGames < 1 || numberGames>10);
    return numberGames;
}
int randomNumber(int from, int to)
{
    return rand() % (to - from + 1) + from;
}

enGameChoice getComputerChoice()
{
    return (enGameChoice)randomNumber(1, 3);
}

enWinner whoWonTheRound(stRoundInfo roundInfo)
{

    if (roundInfo.player1Choice == roundInfo.computerChoice)
        return enWinner::draw;


    switch (roundInfo.player1Choice)
    {
    case enGameChoice::stone:
        return (roundInfo.computerChoice == enGameChoice::paper) ? enWinner::computer : enWinner::player1;
    case enGameChoice::paper:
        return (roundInfo.computerChoice == enGameChoice::scissors) ? enWinner::computer : enWinner::player1;
    case enGameChoice::scissors:
        return (roundInfo.computerChoice == enGameChoice::stone) ? enWinner::computer : enWinner::player1;
    }
}


enWinner whoWonTheGame(short player1WinTimes, short computerWinTimes)
{
    if (player1WinTimes > computerWinTimes) return enWinner::player1;
    else if (computerWinTimes > player1WinTimes) return enWinner::computer;
    else return enWinner::draw;
}


string choiceName(enGameChoice choice)
{
    string arrGameChoices[3] = { "Stone", "Paper", "Scissors" };
    return arrGameChoices[choice - 1];
}


string winnerName(enWinner Winner)
{
    string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };
    return arrWinnerName[Winner - 1];
}


enGameChoice readPlayer1Choice()
{
    short choice;
    do
    {
        cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
        cin >> choice;
    } while (choice < 1 || choice > 3);
    return (enGameChoice)choice;
}
string tabs(int number)
{
    string tab = "";
    for (int i = 0; i < number; i++)
    {
        tab += "\t";
    }
    return tab;
}

void printRoundResults(stRoundInfo roundInfo)
{
    cout << tabs(2) << "____________ Round [" << roundInfo.roundNumber << "] ____________\n\n";
    cout << tabs(2) << "Player1 Choice: " << choiceName(roundInfo.player1Choice) << endl;
    cout << tabs(2) << "Computer Choice: " << choiceName(roundInfo.computerChoice) << endl;
    cout << tabs(2) << "Round Winner   : [" << roundInfo.winnerName << "]\n";
    cout << tabs(2) << "_________________________________________\n" << endl;
}

void showGameOverScreen()
{
    cout << tabs(3) << "_____________________________________________" << endl << endl;
    cout << tabs(3) << "          ++  G A M E   O V E R  ++          " << endl;
    cout << tabs(3) << "_____________________________________________" << endl << endl;
}
stGameResults fillGameResults(int gameRounds, short player1WinTimes, short computerWinTimes, short drawTimes)
{
    stGameResults gameresult;
    gameresult.gameRounds = gameRounds;
    gameresult.player1WinTimes = player1WinTimes;
    gameresult.computerWinTimes = computerWinTimes;
    gameresult.drawTimes = drawTimes;
    gameresult.gameWinner = whoWonTheGame(gameresult.player1WinTimes, gameresult.computerWinTimes);
    gameresult.winnerName = winnerName(gameresult.gameWinner);
    return gameresult;
}
void setWinnerScreencolor(enWinner winner)
{
    switch (winner)
    {
    case enWinner::computer:
        system("color 4F");
        cout << "\a";
        break;
    case enWinner::player1:
        system("color 2F");
        break;
    default:
        system("color 6F");
        break;
    }
}
stGameResults playGame(short howManyRounds)
{
    stRoundInfo roundInfo;
    short player1WinTimes = 0, computerWinTimes = 0, drawTimes = 0;

    for (short gameRound = 1; gameRound <= howManyRounds; gameRound++)
    {

        cout << "Round [" << gameRound << "] begins:\n";
        roundInfo.roundNumber = gameRound;
        roundInfo.player1Choice = readPlayer1Choice();
        roundInfo.computerChoice = getComputerChoice();
        roundInfo.winner = whoWonTheRound(roundInfo);
        roundInfo.winnerName = winnerName(roundInfo.winner);

        if (roundInfo.winner == enWinner::player1)
            player1WinTimes++;
        else if (roundInfo.winner == enWinner::computer)
            computerWinTimes++;
        else
            drawTimes++;

        printRoundResults(roundInfo);
        setWinnerScreencolor(roundInfo.winner);
    }

    return fillGameResults(howManyRounds, player1WinTimes, computerWinTimes, drawTimes);
}

void showFinalgameResult(stGameResults gameResults)
{
    cout << tabs(3) << "____________ The Game Has Ended________________" << endl << endl;
    cout << tabs(3) << "game rounds is : " << gameResults.gameRounds << endl;
    cout << tabs(3) << "player1 won times : " << gameResults.player1WinTimes << endl;
    cout << tabs(3) << "computer won times : " << gameResults.computerWinTimes << endl;
    cout << tabs(3) << "draw times : " << gameResults.drawTimes << endl;
    cout << tabs(3) << "final winner :" << gameResults.winnerName << endl;
    cout << tabs(3) << "________________________________________________" << endl;
    setWinnerScreencolor(gameResults.gameWinner);
}
void resetScreen()
{
    system("color 0F");
    system("cls");

}

void startGame()
{
    char playAgain = 'Y';

    do
    {
        resetScreen();
        stGameResults gameResults = playGame(numbertheGames());
        showGameOverScreen();
        showFinalgameResult(gameResults);
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');
}


int main()
{
    srand((unsigned)time(NULL));
    startGame();
    return 0;
}