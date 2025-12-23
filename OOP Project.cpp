#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

// ---------------------------------------------------
// 1. Helper Functions - Make input safe and easy
// ---------------------------------------------------

int askForNumber(string question, int smallest, int largest) {
    int answer;
    string userInput;
    while (true) {
        cout << question;
        getline(cin, userInput); 
        stringstream converter(userInput);
        if (converter >> answer && converter.eof()) {
            if (answer >= smallest && answer <= largest) {
                return answer;
            }
        }
        cout << " Please enter a number between " << smallest << " and " << largest << ".\n";
    }
}

string askForText(string question) {
    string answer;
    cout << question;
    getline(cin, answer);
    return answer;
}

// ---------------------------------------------------
// 2. Difficulty Levels - Easy, Medium, Hard
// ---------------------------------------------------

enum DifficultyLevel {
    EASY,
    MEDIUM,
    HARD
};

string getDifficultyName(DifficultyLevel level) {
    if (level == EASY) return "Easy";
    if (level == MEDIUM) return "Medium";
    if (level == HARD) return "Hard";
    return "Unknown";
}

int getPointsForDifficulty(DifficultyLevel level) {
    if (level == EASY) return 1;
    if (level == MEDIUM) return 2;
    if (level == HARD) return 3;
    return 1;
}

// ---------------------------------------------------
// 3. One Single Riddle (Question + Options)
// ---------------------------------------------------

class Riddle {
private:
    string questionText;
    string fourOptions[4];
    int correctOption;
    DifficultyLevel difficulty;

public:
    Riddle(string q, string op1, string op2, string op3, string op4, int correct, DifficultyLevel diff) {
        questionText = q;
        fourOptions[0] = op1;
        fourOptions[1] = op2;
        fourOptions[2] = op3;
        fourOptions[3] = op4;
        correctOption = correct;
        difficulty = diff;
    }

    void showQuestion() {
        cout << "\n[" << getDifficultyName(difficulty) << "] " << questionText << endl;
        for (int i = 0; i < 4; i++) {
            cout << " " << (i + 1) << ") " << fourOptions[i] << endl;
        }
    }

    void useFiftyFiftyLifeline() {
        cout << "\n=== 50-50 Lifeline Used! Only two options remain ===\n";
        cout << " " << correctOption << ") " << fourOptions[correctOption - 1] << endl;
        
        vector<int> wrongAnswers;
        for (int i = 1; i <= 4; i++) {
            if (i != correctOption) {
                wrongAnswers.push_back(i);
            }
        }
        
        int randomWrong = wrongAnswers[rand() % wrongAnswers.size()];
        cout << " " << randomWrong << ") " << fourOptions[randomWrong - 1] << endl;
    }

    bool isAnswerCorrect(int playerChoice) {
        return playerChoice == correctOption;
    }

    int getCorrectAnswerNumber() {
        return correctOption;
    }

    int getPoints() {
        return getPointsForDifficulty(difficulty);
    }
};

// ---------------------------------------------------
// 4. Category - Holds riddles for one topic
// ---------------------------------------------------

class QuizCategory {
protected:
    string categoryName;
    vector<Riddle> easyQuestions;
    vector<Riddle> mediumQuestions;
    vector<Riddle> hardQuestions;

public:
    QuizCategory(string name) {
        categoryName = name;
    }

    virtual void prepareAllQuestions() = 0;

    vector<Riddle> getQuestions(DifficultyLevel level) {
        prepareAllQuestions(); 
        if (level == EASY) return easyQuestions;
        if (level == MEDIUM) return mediumQuestions;
        if (level == HARD) return hardQuestions;
        return easyQuestions;
    }

    string getCategoryName() {
        return categoryName;
    }
};

// ---------------------------------------------------
// 5. Specific Categories (GK, Funny, Logic)
// ---------------------------------------------------

class GeneralKnowledgeCategory : public QuizCategory {
public:
    GeneralKnowledgeCategory() : QuizCategory("General Knowledge") {}
    void prepareAllQuestions() override {
        easyQuestions.clear();
        mediumQuestions.clear();
        hardQuestions.clear();
        
        easyQuestions.push_back(Riddle("What is the capital of France?", "London", "Berlin", "Paris", "Madrid", 3, EASY));
        easyQuestions.push_back(Riddle("How many colors in a rainbow?", "5", "6", "7", "8", 3, EASY));
        
        mediumQuestions.push_back(Riddle("Who painted the Mona Lisa?", "Picasso", "Van Gogh", "Da Vinci", "Michelangelo", 3, MEDIUM));
        mediumQuestions.push_back(Riddle("What is the largest planet in our solar system?", "Earth", "Saturn", "Jupiter", "Mars", 3, MEDIUM));
        
        hardQuestions.push_back(Riddle("What is the currency of Japan?", "Yuan", "Yen", "Won", "Rupee", 2, HARD));
        hardQuestions.push_back(Riddle("In which year did World War II end?", "1943", "1945", "1950", "1939", 2, HARD));
    }
};

class FunnyRiddlesCategory : public QuizCategory {
public:
    FunnyRiddlesCategory() : QuizCategory("Funny Riddles") {}
    void prepareAllQuestions() override {
        easyQuestions.clear();
        mediumQuestions.clear();
        hardQuestions.clear();
        easyQuestions.push_back(Riddle("What do you call fake spaghetti?", "Pasta", "Noodles", "Impasta", "Fakegetti", 3, EASY));
        easyQuestions.push_back(Riddle("Why can't you hear a pterodactyl go to the bathroom?", "It's extinct", "It's quiet", "The P is silent", "It flies", 3, EASY));
        mediumQuestions.push_back(Riddle("What has keys but can't open locks?", "A map", "A piano", "A computer", "A door", 2, MEDIUM));
        hardQuestions.push_back(Riddle("The person who makes it sells it. The person who buys it never uses it. What is it?", "A book", "A coffin", "A gift", "A car", 2, HARD));
    }
};

class LogicRiddlesCategory : public QuizCategory {
public:
    LogicRiddlesCategory() : QuizCategory("Logic Riddles") {}
    void prepareAllQuestions() override {
        easyQuestions.clear();
        mediumQuestions.clear();
        hardQuestions.clear();
        easyQuestions.push_back(Riddle("What disappears when you say its name?", "Darkness", "Silence", "Light", "Sound", 2, EASY));
        easyQuestions.push_back(Riddle("What has a head and a tail but no body?", "A coin", "A snake", "A river", "A bed", 1, EASY));
        mediumQuestions.push_back(Riddle("The more you take, the more you leave behind. What am I?", "Time", "Footsteps", "Money", "Food", 2, MEDIUM));
        hardQuestions.push_back(Riddle("A man walks into a bar and asks for water. The bartender pulls out a gun. The man says 'Thank you' and leaves. Why?", "He was thirsty", "He had hiccups", "He was scared", "He was robbed", 2, HARD));
    }
};

// ---------------------------------------------------
// 6. Player - Stores name, score, login info
// ---------------------------------------------------

class Player {
private:
    string playerName;
    string username;
    string password;
    int totalScore;
    string filename = "players.txt"; 

public:
    Player() {
        totalScore = 0;
    }

    bool createAccount() {
        playerName = askForText("Enter your full name: ");
        username = askForText("Choose a username: ");
        password = askForText("Choose a password: ");
        
        ifstream checkFile(filename);
        string line;
        while (getline(checkFile, line)) {
            size_t firstBar = line.find('|');
            size_t secondBar = line.find('|', firstBar + 1);
            if (secondBar != string::npos) {
                string existingUsername = line.substr(firstBar + 1, secondBar - firstBar - 1);
                if (existingUsername == username) {
                    cout << "Sorry, that username is already taken.\n";
                    return false;
                }
            }
        }
        checkFile.close();

        ofstream saveFile(filename, ios::app);
        saveFile << playerName << "|" << username << "|" << password << "|0\n";
        saveFile.close();
        totalScore = 0;
        cout << "Account created successfully!\n";
        return true;
    }

    bool login() {
        username = askForText("Enter your username: ");
        password = askForText("Enter your password: ");
        ifstream file(filename);
        if (!file) {
            cout << "No players found. Please sign up first.\n";
            return false;
        }
        string line;
        while (getline(file, line)) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            if (p1 != string::npos && p2 != string::npos && p3 != string::npos) {
                string savedUsername = line.substr(p1 + 1, p2 - p1 - 1);
                string savedPassword = line.substr(p2 + 1, p3 - p2 - 1);
                if (savedUsername == username && savedPassword == password) {
                    playerName = line.substr(0, p1);
                    totalScore = stoi(line.substr(p3 + 1));
                    cout << "Welcome back, " << playerName << "! Your score: " << totalScore << endl;
                    file.close();
                    return true;
                }
            }
        }
        cout << "Wrong username or password.\n";
        return false;
    }

    void addScore(int points) {
        totalScore += points;
    }
    int getScore() {
        return totalScore;
    }
    string getName() {
        return playerName;
    }

    void saveProgress() {
        vector<string> allLines;
        string line;
        bool found = false;
        ifstream readFile(filename);
        while (getline(readFile, line)) {
            size_t p1 = line.find('|');
            if (p1 != string::npos) {
                size_t p2 = line.find('|', p1 + 1);
                if (p2 != string::npos) {
                    string userInLine = line.substr(p1 + 1, p2 - p1 - 1);
                    if (userInLine == username) {
                        line = playerName + "|" + username + "|" + password + "|" + to_string(totalScore);
                        found = true;
                    }
                }
            }
            allLines.push_back(line);
        }
        readFile.close();
        if (!found) {
            allLines.push_back(playerName + "|" + username + "|" + password + "|" + to_string(totalScore));
        }
        ofstream writeFile(filename);
        for (string l : allLines) {
            writeFile << l << "\n";
        }
        writeFile.close();
    }
};

// ---------------------------------------------------
// 7. The Game Itself
// ---------------------------------------------------

class RiddleGame {
private:
    bool canUseLifeline = true;
public:
    void startRound(QuizCategory* category, Player& player, DifficultyLevel level) {
        vector<Riddle> questions = category->getQuestions(level);
        if (questions.empty()) {
            cout << "No questions available for this level!\n";
            return;
        }
        
        random_shuffle(questions.begin(), questions.end());
        canUseLifeline = true;
        int pointsThisRound = 0;
        
        cout << "\n=== Starting " << category->getCategoryName();
        cout << " - " << getDifficultyName(level) << " Level ===\n";
        cout << "Each correct answer = " << getPointsForDifficulty(level) << " points!\n\n";

        for (Riddle q : questions) {
            q.showQuestion();
            int playerAnswer = askForNumber("Your answer (1-4) or 0 for 50-50 lifeline: ", 0, 4);
            if (playerAnswer == 0) {
                if (canUseLifeline) {
                    canUseLifeline = false;
                    q.useFiftyFiftyLifeline();
                    playerAnswer = askForNumber("Now choose your final answer (1-4): ", 1, 4);
                } else {
                    cout << "You already used your lifeline!\n";
                    playerAnswer = askForNumber("Enter your answer (1-4): ", 1, 4);
                }
            }
            if (q.isAnswerCorrect(playerAnswer)) {
                int pts = q.getPoints();
                cout << "Correct! You earn " << pts << " points!\n\n";
                pointsThisRound += pts;
            } else {
                cout << "Wrong! The correct answer was " << q.getCorrectAnswerNumber() << ".\n\n";
            }
        }

        player.addScore(pointsThisRound);
        cout << "=== Round Finished! ===\n";
        cout << "You earned " << pointsThisRound << " points this round.\n";
        cout << "Total Score Now: " << player.getScore() << endl;
        player.saveProgress();
    }
};

// ---------------------------------------------------
// 8. Main Function
// ---------------------------------------------------

int main() {
    srand(time(0)); 
    cout << "========================================\n";
    cout << " Welcome to the Riddle Quiz Game! \n";
    cout << "========================================\n\n";

    Player currentPlayer;
    RiddleGame game;

    bool isLoggedIn = false;
    while (!isLoggedIn) {
        int choice = askForNumber("1. Sign Up\n2. Log In\nChoose an option: ", 1, 2);
        if (choice == 1) {
            isLoggedIn = currentPlayer.createAccount();
        } else {
            isLoggedIn = currentPlayer.login();
        }
    }

    string playAgain;
    do {
        cout << "\nChoose a Category:\n";
        cout << "1. General Knowledge\n";
        cout << "2. Funny Riddles\n";
        cout << "3. Logic Riddles\n";
        int categoryChoice = askForNumber("Enter choice (1-3): ", 1, 3);
        
        cout << "\nChoose Difficulty:\n";
        cout << "1. Easy (+1 point)\n";
        cout << "2. Medium (+2 points)\n";
        cout << "3. Hard (+3 points)\n";
        int difficultyChoice = askForNumber("Enter difficulty (1-3): ", 1, 3);

        DifficultyLevel selectedLevel = EASY;
        if (difficultyChoice == 2) selectedLevel = MEDIUM;
        if (difficultyChoice == 3) selectedLevel = HARD;

        QuizCategory* chosenCategory = nullptr;
        if (categoryChoice == 1) {
            chosenCategory = new GeneralKnowledgeCategory();
        } else if (categoryChoice == 2) {
            chosenCategory = new FunnyRiddlesCategory();
        } else {
            chosenCategory = new LogicRiddlesCategory();
        }

        game.startRound(chosenCategory, currentPlayer, selectedLevel);
        delete chosenCategory; 

        cout << "\nType 'stop' to quit, or press Enter to play again: ";
        getline(cin, playAgain);
    } while (playAgain != "stop" && playAgain != "STOP");

    cout << "\nThank you for playing, " << currentPlayer.getName() << "!\n";
    cout << "Your final score: " << currentPlayer.getScore() << endl;
    cout << "Goodbye! Come back soon!\n";

    return 0;
}