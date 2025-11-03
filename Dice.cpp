#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Player {
    std::string name;
    int score;
    int rerolls;
    std::string bet;
    int betNumber; // For specific number bets
    int roll;
};

void displayBetMenu(Player& player, int diceSides) {
    std::cout << player.name << ", choose your bet:\n";
    std::cout << "1. High\n";
    std::cout << "2. Low\n";
    std::cout << "3. Odd\n";
    std::cout << "4. Even\n";
    std::cout << "5. Specific number\n";
    int choice;
    std::cin >> choice;
    player.betNumber = -1; // Reset
    switch (choice) {
    case 1: player.bet = "High"; break;
    case 2: player.bet = "Low"; break;
    case 3: player.bet = "Odd"; break;
    case 4: player.bet = "Even"; break;
    case 5: {
        int num;
        do {
            std::cout << "Enter the specific number (1-" << diceSides << "): ";
            std::cin >> num;
            if (num < 1 || num > diceSides) {
                std::cout << "Invalid number. Please enter a number between 1 and " << diceSides << ".\n";
            }
        } while (num < 1 || num > diceSides);
        player.bet = "Number";
        player.betNumber = num;
        break;
    }
    default: player.bet = "None"; break;
    }
}

// Returns true if bet is won, false if lost
bool resolveBet(Player& player, int diceSides) {
    if (player.bet == "High") {
        if (player.roll > diceSides / 2) {
            player.score += 1;
            std::cout << "High bet correct! +1 point.\n";
            return true;
        }
        else {
            player.score -= 1;
            std::cout << "High bet incorrect! -1 point.\n";
            return false;
        }
    }
    else if (player.bet == "Low") {
        if (player.roll <= diceSides / 2) {
            player.score += 1;
            std::cout << "Low bet correct! +1 point.\n";
            return true;
        }
        else {
            player.score -= 1;
            std::cout << "Low bet incorrect! -1 point.\n";
            return false;
        }
    }
    else if (player.bet == "Odd") {
        if (player.roll % 2 == 1) {
            player.score += 2;
            std::cout << "Odd bet correct! +2 points.\n";
            return true;
        }
        else {
            player.score -= 2;
            std::cout << "Odd bet incorrect! -2 points.\n";
            return false;
        }
    }
    else if (player.bet == "Even") {
        if (player.roll % 2 == 0) {
            player.score += 2;
            std::cout << "Even bet correct! +2 points.\n";
            return true;
        }
        else {
            player.score -= 2;
            std::cout << "Even bet incorrect! -2 points.\n";
            return false;
        }
    }
    else if (player.bet == "Number") {
        if (player.roll == player.betNumber) {
            std::cout << "Number bet correct!\n";
            return true;
        }
        else {
            player.score -= 2;
            std::cout << "Number bet incorrect! -2 points.\n";
            return false;
        }
    }
    return false;
}

void displayActionMenu(Player& player) {
    std::cout << "Choose your reward:\n";
    std::cout << "1. Add " << player.betNumber << " points to your score\n";
    std::cout << "2. Replenish rerolls by 1 (max 3)\n";
    int reward;
    std::cin >> reward;
    if (reward == 1) {
        player.score += player.betNumber;
        std::cout << player.name << "'s score is now " << player.score << std::endl;
    }
    else if (reward == 2) {
        if (player.rerolls < 3) {
            player.rerolls += 1;
            std::cout << player.name << "'s rerolls are now " << player.rerolls << std::endl;
        }
        else {
            std::cout << "Rerolls cannot exceed 3.\n";
        }
    }
    else {
        std::cout << "Invalid choice. No reward applied.\n";
    }
}

int players(std::vector<std::string>& playerNames)
{
    int numPlayers;
    std::cout << "Enter number of players: ";
    std::cin >> numPlayers;
    while (numPlayers < 2) {
        std::cout << "Invalid number of players. Please enter a number greater than 2: ";
        std::cin >> numPlayers;
    }

    playerNames.resize(numPlayers);
    for (int i = 0; i < numPlayers; ++i) {
        std::cout << "Enter name for Player " << (i + 1) << ": ";
        std::cin >> playerNames[i];
    }
    return numPlayers;
}

void playGame()
{
    int basePoints;
    std::cout << "Enter base points for each player: ";
    std::cin >> basePoints;

    int diceSides;
    std::cout << "Enter number of sides for the dice (must be even): ";
    std::cin >> diceSides;
    while (diceSides < 2 || diceSides % 2 != 0) {
        std::cout << "Invalid number of sides. Please enter an even number greater than 1: ";
        std::cin >> diceSides;
    }

    int winningScore;
    std::cout << "Enter the winning score: ";
    std::cin >> winningScore;
    while (winningScore < 1) {
        std::cout << "Winning score must be at least 1. Enter again: ";
        std::cin >> winningScore;
    }

    std::vector<std::string> playerNames;
    int numPlayers = players(playerNames);

    // Sort player names alphabetically
    std::sort(playerNames.begin(), playerNames.end());

    // Initialize players
    std::vector<Player> playersList(numPlayers);
    for (int i = 0; i < numPlayers; ++i) {
        playersList[i].name = playerNames[i];
        playersList[i].score = basePoints;
        playersList[i].rerolls = 3;
        playersList[i].roll = 0;
        playersList[i].betNumber = -1;
    }

    bool gameWon = false;
    while (!gameWon) {
        for (auto& player : playersList) {
            // Show current points and rerolls at the start of turn
            std::cout << "\n" << player.name << "'s turn. Current score: " << player.score
                << ", rerolls: " << player.rerolls << std::endl;

            displayBetMenu(player, diceSides);

            // Reroll loop: only resolve bet after accepting roll
            bool accepted = false;
            while (!accepted) {
                std::cout << "Gamemaster: Enter dice roll for " << player.name << ": ";
                std::cin >> player.roll;
                while (player.roll < 1 || player.roll > diceSides) {
                    std::cout << "Invalid roll. Enter a value between 1 and " << diceSides << ": ";
                    std::cin >> player.roll;
                }

                // Preview result, but do not apply points yet
                bool betWonPreview = false;
                if (player.bet == "High") {
                    betWonPreview = (player.roll > diceSides / 2);
                    std::cout << "High bet " << (betWonPreview ? "would be correct." : "would be incorrect.") << std::endl;
                }
                else if (player.bet == "Low") {
                    betWonPreview = (player.roll <= diceSides / 2);
                    std::cout << "Low bet " << (betWonPreview ? "would be correct." : "would be incorrect.") << std::endl;
                }
                else if (player.bet == "Odd") {
                    betWonPreview = (player.roll % 2 == 1);
                    std::cout << "Odd bet " << (betWonPreview ? "would be correct." : "would be incorrect.") << std::endl;
                }
                else if (player.bet == "Even") {
                    betWonPreview = (player.roll % 2 == 0);
                    std::cout << "Even bet " << (betWonPreview ? "would be correct." : "would be incorrect.") << std::endl;
                }
                else if (player.bet == "Number") {
                    betWonPreview = (player.roll == player.betNumber);
                    std::cout << "Number bet " << (betWonPreview ? "would be correct." : "would be incorrect.") << std::endl;
                }

                if (betWonPreview || player.rerolls == 0) {
                    accepted = true;
                }
                else {
                    std::cout << player.name << ", you have " << player.rerolls << " rerolls left.\n";
                    std::cout << "Do you want to accept this result or use a reroll?\n";
                    std::cout << "1. Accept\n2. Reroll\n";
                    int choice;
                    std::cin >> choice;
                    if (choice == 1) {
                        accepted = true;
                    }
                    else if (choice == 2) {
                        player.rerolls--;
                        std::cout << "Reroll used. Remaining rerolls: " << player.rerolls << std::endl;
                    }
                    else {
                        std::cout << "Invalid choice. Please choose again.\n";
                    }
                }
            }

            // Now apply the bet result
            bool betWon = resolveBet(player, diceSides);
            if (betWon && player.bet == "Number") {
                displayActionMenu(player);
            }

            std::cout << "\n" << player.name << "'s turn. Current score: " << player.score << ", rerolls: " << player.rerolls << std::endl;
            std::cout << "----------------------------------------\n";

            if (player.score >= winningScore) {
                std::cout << player.name << " has reached the winning score and wins the game!\n";
                gameWon = true;
                break;
            }
        }
    }
}

int main()
{
    playGame();
}
