#include <iostream>
#include <cstdlib>
using namespace std;

enum enGameChoice { Rock = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
	short RoundNumber;
	enGameChoice PlayerChoice, ComputerChoice;
	enWinner Winner;
	string WinnerName;
};

struct stGameInfo
{
	short TotalRounds, PlayerWins, ComputerWins, Draws;
	enWinner GameWinner;
	string WinnerName;
};

int RandomNumber(int From, int To)
{
	int RandomNumber;
	RandomNumber = rand() % (To - From + 1) + From;
	return RandomNumber;
}

string WinnerName(enWinner Winner)
{
	string arrWinnerName[3] = { "Player","Computer","No Winner" };
	return arrWinnerName[Winner - 1];
}

string ChoiceName(enGameChoice GameChoice)
{
	string arrGameChoice[3] = { "Rock","Paper","Scissors" };
	return arrGameChoice[GameChoice - 1];
}
void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player:
		system("color 2F");//turn screen to green
		break;
	case enWinner::Computer:
		system("color 4F");//turn screen to red
		break;
	default:
		system("color 6F");//turn screen to yellow
		break;
	}
}
enGameChoice ReadPlayerChoice()
{
	short PlayerChoice = 1;
	do
	{
		cout << "\nYour Choice: [1]:Rock, [2]:Paper, [3]:Scissors.";
		cin >> PlayerChoice;

	} while (PlayerChoice < 1 || PlayerChoice > 3);
	return enGameChoice(PlayerChoice);
}
enGameChoice GetComputerChoice()
{
	return enGameChoice(RandomNumber(1, 3));
}
enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.PlayerChoice == RoundInfo.ComputerChoice)
	{
		return enWinner::Draw;
	}
	switch(RoundInfo.PlayerChoice)
	{
	case enGameChoice::Rock:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Rock)
		{
			return enWinner::Computer;
		}
		break;
	}

	return enWinner::Player;
}



void PrintRoundResult(stRoundInfo RoundInfo)
{
	cout << "____________Round [" << RoundInfo.RoundNumber << "]____________\n\n";
	cout << "Player[1] Choice: " << ChoiceName(RoundInfo.PlayerChoice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner: " << RoundInfo.WinnerName << endl;
	cout << "_________________________________\n" << endl;
	SetWinnerScreenColor(RoundInfo.Winner);
}
enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
{
	if (PlayerWinTimes > ComputerWinTimes)
		return enWinner::Player;
	else if (PlayerWinTimes < ComputerWinTimes)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}
stGameInfo FillGameInfo(short GameRounds, short PlayerWinTimes, short ComputerWinTimes, short DrawTimes)
{
	stGameInfo GameInfo;
	GameInfo.TotalRounds = GameRounds;
	GameInfo.PlayerWins = PlayerWinTimes;
	GameInfo.ComputerWins = ComputerWinTimes;
	GameInfo.Draws = DrawTimes;
	GameInfo.GameWinner = WhoWonTheGame(PlayerWinTimes, ComputerWinTimes);
	GameInfo.WinnerName = WinnerName(GameInfo.GameWinner);
	return GameInfo;
}
stGameInfo PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short PlayerWinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;
	for (int GameRound = 1;GameRound <= HowManyRounds;GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins:\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.PlayerChoice = ReadPlayerChoice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);
		if (RoundInfo.Winner == enWinner::Player)
			PlayerWinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;
		PrintRoundResult(RoundInfo);
	}
	return FillGameInfo(HowManyRounds, PlayerWinTimes, ComputerWinTimes, DrawTimes);
}

string Tabs(short NumberOfTabs)
{
	string t = "";
	for (int i = 1;i < NumberOfTabs;i++)
	{
		t += "\t";
	}
	return t;
}
void ShowGameOverScreen()
{
	cout << Tabs(2) << "__________________________________________________________\n\n";
	cout << Tabs(2) << "                +++ G a m e O v e r+++ \n";
	cout << Tabs(2) << "__________________________________________________________\n\n";
}

void ShowFinalGameInfo(stGameInfo GameInfo)
{
	cout << Tabs(2) << "_____________________ [Game Results]_____________________\n\n";
	cout << Tabs(2) << "Game Rounds : " << GameInfo.TotalRounds << endl;
	cout << Tabs(2) << "Player1 won times : " << GameInfo.PlayerWins << endl;
	cout << Tabs(2) << "Computer won times : " << GameInfo.ComputerWins << endl;
	cout << Tabs(2) << "Draw times : " << GameInfo.Draws << endl;
	cout << Tabs(2) << "Final Winner : " << GameInfo.WinnerName << endl;
	cout << Tabs(2) << "_______________	____________________________________________\n";
	SetWinnerScreenColor(GameInfo.GameWinner);
}
int ReadHowManyRounds()
{
	short GameRounds = 1;
	do
	{
		cout << "How Many Rounds 1 to 10 ?\n";
		cin >> GameRounds;
	} while (GameRounds < 1 || GameRounds>10);
	return GameRounds;
}
void ResetScreen()
{
	system("cls");
	system("color 0F");
}
void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		stGameInfo GameInfo = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameInfo(GameInfo);
		cout << endl << Tabs(3) << "Do you want to play again? Y/N ";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();
	return 0;
}