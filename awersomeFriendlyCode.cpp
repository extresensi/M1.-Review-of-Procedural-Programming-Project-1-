#include <iostream>
#include <string>
#include <random>

using namespace std;

// Function Prototypes
string getHumanChoice();
string getComputerChoice();
int determineRoundWinner(string human, string computer);
void updateScores(int result, int &humanScore, int &computerScore);
void displayRoundResult(string human, string computer, int result);
void displayTournamentWinner(int humanScore, int computerScore);

// =============================
// Main Function
// =============================
int main()
{
    int humanScore = 0;
    int computerScore = 0;
    string humanChoice;

    cout << "=== Rock, Paper, Scissors Tournament ===" << endl;

    // Game loop
    while (true)
    {
        humanChoice = getHumanChoice();

        if (humanChoice == "quit")
        {
            break;
        }

        string computerChoice = getComputerChoice();

        int result = determineRoundWinner(humanChoice, computerChoice);

        displayRoundResult(humanChoice, computerChoice, result);

        updateScores(result, humanScore, computerScore);

        cout << "Current Score - You: " << humanScore
             << " Computer: " << computerScore << endl << endl;
    }

    displayTournamentWinner(humanScore, computerScore);

    return 0;
}

// =============================
// Function Definitions
// =============================

// Prompts user and validates input
string getHumanChoice()
{
    string choice;

    while (true)
    {
        cout << "\nEnter rock, paper, scissors, or quit: ";
        cin >> choice;

        if (choice == "rock" || choice == "paper" ||
            choice == "scissors" || choice == "quit")
        {
            return choice;
        }
        else
        {
            cout << "Invalid input. Please try again." << endl;
        }
    }
}

// Generates computer choice using <random>
string getComputerChoice()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 3);

    int number = dist(gen);

    if (number == 1)
        return "rock";
    else if (number == 2)
        return "paper";
    else
        return "scissors";
}

// Determines round winner
// Returns: 0 = draw, 1 = human wins, 2 = computer wins
int determineRoundWinner(string human, string computer)
{
    if (human == computer)
        return 0;

    if ((human == "rock" && computer == "scissors") ||
        (human == "paper" && computer == "rock") ||
        (human == "scissors" && computer == "paper"))
        return 1;

    return 2;
}

// Updates scores using reference parameters
void updateScores(int result, int &humanScore, int &computerScore)
{
    if (result == 1)
        humanScore++;
    else if (result == 2)
        computerScore++;
}

// Displays round result
void displayRoundResult(string human, string computer, int result)
{
    cout << "\nYou chose: " << human << endl;
    cout << "Computer chose: " << computer << endl;

    if (result == 0)
        cout << "This round is a draw!" << endl;
    else if (result == 1)
        cout << "You win this round!" << endl;
    else
        cout << "Computer wins this round!" << endl;
}

// Displays final tournament result
void displayTournamentWinner(int humanScore, int computerScore)
{
    cout << "\n=== Final Tournament Results ===" << endl;
    cout << "Your Score: " << humanScore << endl;
    cout << "Computer Score: " << computerScore << endl;

    if (humanScore > computerScore)
        cout << "You are the tournament winner!" << endl;
    else if (computerScore > humanScore)
        cout << "Computer wins the tournament!" << endl;
    else
        cout << "The tournament ends in a draw!" << endl;
}
