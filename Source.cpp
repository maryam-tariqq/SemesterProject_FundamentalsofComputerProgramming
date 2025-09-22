#include <iostream>
#include <conio.h>
#include <iomanip>
#include <string>
#include <cctype>
#include <thread>
#include <chrono>
#include <stdlib.h>
#include <Windows.h>
#include <stdio.h>
#include<limits>

using namespace std;

//Global variables
string name; //name of player
int press;
int health = 100;
int views = 0;
int correctAnswers = 0;  //for level 1 answer check
int correctAnswers2 = 0; //for level 2 answer check
int correctAnswers3 = 0; //for level 3 answer check
int correctAnswers4 = 0; //for level 4 answer check
int correctAnswers5 = 0; //for level 5 answer check
int totalCheckAns = 0;
int win = 0; //for map function
bool mazeCompleted;

void Initial_Description();

void Instructions();
//For any number other than 1,2,3
void ForInvalidInput();
// Function to check if a number is already in the array
bool isUnique(const int arr[], int size, int num);

//Game over 
void gameOver();

//Level-01
void converseWithNPC(int& trustLevel);
void Level_1();

//Level-02
const int rows = 5;
const int cols = 5;
void printMaze(const char maze[][cols], int, int);
void clearScreen();
void maze();
void Level_2();

//Level-03
void displayOptions();
void makeDecision(char, int&, int&, bool&);
void handleEvent(int&, int&, bool&);
void Level_3();

//Level-04
const int MAZE_SIZE = 10;
void printMaze(int, int);
bool navigateMaze();
void Level_4();

//Level-05
void Level_5();

//main function
int main() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Get the current console attributes
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    WORD originalAttributes = consoleInfo.wAttributes;

    // Set initial text color (e.g., green text on black background)
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);

    Initial_Description();

    while (true) {
        cout << "Choose an option:" << endl;
        cout << "1. Start the game" << endl;
        cout << "2. Health and views" << endl;
        cout << "3. Instructions" << endl;
        cout << "4. Quit" << endl;

        cin >> press;

        switch (press) {
        case 1:
        {
            Level_1();
            totalCheckAns = correctAnswers;
            if (correctAnswers == 0 || correctAnswers == 1) {
                cout << "Sorry you have failed the level " << endl;
                cout << "\t\t\t\t\t\t\t\t\t-------------GAME OVER--------------\t\t\t\t\t\t\t\t\t" << endl;
                return 0;
            }
            if (correctAnswers == 3) {
                views += 100000;
                cout << "You currently hold " << views << " views" << endl;
            }
            else if (correctAnswers == 2) {
                views += 90000;
                cout << "You currently hold " << views << " views" << endl;
            }
            if (correctAnswers >= 2) {
                cout << "Congratulations! You have passed the level!" << endl;
                cout << "Press any key to continue" << endl;
                _getch();
                cout << endl;
                cout << "Now you move onto level-02" << endl;
                cout << "Health: " << health << " | Views: " << views << endl;
                cout << "Press any key to continue" << endl;
                _getch();
                cout << endl;
                SetConsoleTextAttribute(hConsole, originalAttributes);
                Level_2();
                if (win == 1 && correctAnswers2 >= 2) {
                    cout << "Congratulations! You have passed the level." << endl;
                    cout << "You may now proceed to level-03" << endl;
                    cout << "Health: " << health << " | Views: " << views << endl;
                    cout << "Press any key to continue" << endl;
                    _getch();
                    cout << endl;
                    Level_3();
                    if (correctAnswers3 >= 2) {
                        cout << "Congratulations! You have passed the level." << endl;
                        cout << "You may now proceed to level-04" << endl;
                        cout << "Health: " << health << " | Views: " << views << endl;
                        cout << "Press any key to continue" << endl;
                        _getch();
                        cout << endl;
                        SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
                        Level_4();
                        if (correctAnswers4 >= 2 && mazeCompleted) {
                            cout << "Congratulations! You have passed the level." << endl;
                            cout << "You may now proceed to level-05" << endl;
                            cout << "Health: " << health << " | Views: " << views << endl;
                            cout << "Press any key to continue" << endl;
                            _getch();
                            cout << endl;
                            Level_5();
                        }
                        // Add break here to exit the switch after completing Level_5()
                        exit(0);
                        break;
                    }
                }
                // Add break here to exit the switch after completing Level_3()
                break;
            }
        }



        case 2:
            health = 100;
            views = 0;
            cout << "Health of player " << name << " is " << health << " | ";
            cout << "Number of views currently: " << views << endl;
            cout << "Press any key to continue";
            _getch();
            cout << endl;

            break;

        case 3:
            Instructions();
            cout << "Press any key to continue";
            _getch();
            cout << endl;

            break;

        case 4:
            cout << "\t\t\t\t\t\t-------------Thank you for Playing--------------" << endl;
            return 0;


        }
    }

    return 0;
}
//Welcome message
void Initial_Description() {
    cout << "WELCOME to \"Save The Watermelon\"." << endl;
    cout << "Please enter your character's name: ";
    cin >> name;
    cout << "Hello " << name << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "You are a media coverage person in the strip of \"GAZA\". You have been assigned the task of visiting various places in Gaza and spreading awarness on social media regarding the matter." << endl;
    cout << "You will visit many different places in which you will be assigned different tasks and you must complete those tasks." << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
}
//Instruction displayed at the start
void Instructions() {
    cout << "Following are the games instructions: " << endl;
    cout << "1.You will be given certain options in the game. Please press the specific letter to answer the mcq based questions." << endl;
    cout << "2.If you press the wrong option, that shall be considered as an incorrect answer and the question wont be prompted again." << endl;
    cout << "3.To pass a level you must get at least 2 answers correct" << endl;
    cout << "4.When question is asked to save people, be careful about the number you enter as a large number may result in low health." << endl;

}



// Function to check if a number is already in the array
bool isUnique(const int arr[], int size, int num) {
    for (int i = 0; i < size; ++i) {
        if (arr[i] == num) {
            return false;
        }
    }
    return true;
}

void gameOver() {
    cout << "You failed to accomplish the challenges" << endl;
    cout << "\t\t\t\t\t\t\t\t\t------------GAME OVER--------------" << endl;
}

void converseWithNPC(int& trustLevel) {
    trustLevel = 0;
    int choice;
    do {
        cout << "NPC: Welcome to the area. What is your purpose here?" << endl;
        cout << "1. Explain your documentary task" << endl;
        cout << "2. Avoid the question" << endl;
        cout << "3. Show empathy" << endl;
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "NPC: We've heard enough stories. Prove you're different." << endl;
            trustLevel += 4;
            cout << "Trust Level: " << trustLevel << " | Player Health: " << health << endl;
            cout << "Press any key to continue" << endl;
            _getch();
            cout << endl;
            break;
        case 2:
            cout << "NPC: You seem secretive. We don't trust outsiders easily." << endl;
            trustLevel--;
            break;
        case 3:
            cout << "NPC: It's refreshing to see empathy. We might consider sharing our stories." << endl;
            trustLevel += 4;
            cout << "Trust Level: " << trustLevel << " | Player Health: " << health << endl;
            cout << "Press any key to continue" << endl;
            _getch();
            cout << endl;
            break;
        default:
            cout << "Invalid choice. Try again." << endl;
        }
    } while (choice < 1 || choice > 3);
}

void Level_1() {
    cout << "\t\t\t\t\t\t\t\t\t------LEVEL-01------\t\t\t\t\t\t\t\t\t\t\t" << endl;
    cout << "Welcome to level-01. You have just arrived in Gaza and are not familiar with the locals and the community. Your task is to build trust with the locals." << endl;
    cout << "Get your trust level bar to reach 4 to pass the level" << endl;
    int trustLevel = 0, playerHealth = 0;
    converseWithNPC(trustLevel);

    if (trustLevel < 0) {
        cout << "Failed to gain trust of local community" << endl;
        cout << "\t\t\t\t\t\t\t\t\t\t-------Level Failed-------" << endl;
        
        exit(0); // Exit the function to end the level
    }
    cout << "Answer the following questions to increase trust level with local community: " << endl;

    // Seed for random number generation
    srand(static_cast<unsigned>(time(0)));

    // Array to store questions and choices
    string questions[5] = {
        "Name the hospital having the largest capacity in Plaestine?\nA. Al-Shifa\nB. Al-Hussein\nC. Al-Meezan\nD. Ahli Hospital\n",
        "Which pesudonym is used for Palestine on Social Media?\nA. Sword\nB. Watermelon\nC. Shield\nD. Palestinian flag\n",
        "When did the unrest officially begin in palestine?\nA. 1947\nB. 1921\nC. 1968\nD. 2023\n",
        "Which of the following is the political government in Gaza?\nA. Hamas\nB. Hezbullah\nC. Al-Fatah\nD. None\n",
        "In which war the 'Gaza Strip' fell to British Forces?\nA. World War II\nB. 1967 Attack\nC. 2023 Attack\nD. World War I\n"
    };
    // Array to store random question indices
    int selectedIndices[3]{};

    // Generate 3 unique random numbers for selecting questions
    for (int i = 0; i < 3; ++i) {
        int randomIndex;
        do {
            randomIndex = rand() % 5; // Assuming there are 5 questions
        } while (!isUnique(selectedIndices, i, randomIndex));

        selectedIndices[i] = randomIndex;
    }

    for (int i = 0; i < 3; ++i) {
        int index = selectedIndices[i];
        cout << questions[index];

        char userAnswer;
        cout << "Your choice (A/B/C/D): ";
        cin >> userAnswer;

        // Check if the user's answer is correct
        if (userAnswer == 'A' || userAnswer == 'a') {
            if (index == 0 || index == 3) {
                correctAnswers++;
            }
        }
        else if (userAnswer == 'B' || userAnswer == 'b') {
            if (index == 1) {
                correctAnswers++;
            }
        }
        else if (userAnswer == 'C' || userAnswer == 'c') {
            if (index == 2) {
                correctAnswers++;
            }
        }
        else if (userAnswer == 'D' || userAnswer == 'd') {
            if (index == 4) {
                correctAnswers++;
            }
        }
    }

    // Display the result
    cout << "\nYou answered " << correctAnswers << " out of 3 questions correctly.\n";


}

// Function to print the maze with the player's position
void printMaze(const char maze[][cols], int playerRow, int playerCol) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (i == playerRow && j == playerCol) {
                cout << 'P' << ' '; // 'P' represents the player
            }
            else {
                cout << maze[i][j] << ' ';
            }
        }
        cout << endl;
    }
    cout << endl;
}

// Function to clear the console screen
void clearScreen() {
#ifdef _WIN32
    system("cls"); // For Windows
#else
    system("clear"); // For Linux/Unix
#endif
}

// Maze navigation function
void maze() {
    char maze[rows][cols] = {
        {'S', '.', '.', '.', '.'},
        {'.', '#', '#', '.', '.'},
        {'#', '#', 'E', '.', '.'},
        {'.', '#', '#', '#', '.'},
        {'.', '.', '.', '.', '.'}
    };

    int playerRow = 0;
    int playerCol = 0;

    // Find the starting position of the player ('S')
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (maze[i][j] == 'S') {
                playerRow = i;
                playerCol = j;
                break;
            }
        }
    }

    // Game loop
    char move;
    while (true) {

        // Clear console
        clearScreen();

        // Print the maze with the player's position
        printMaze(maze, playerRow, playerCol);

        // Print current location
        cout << "Current Location: Row " << playerRow << ", Column " << playerCol << endl;

        // Get player move
        cout << "Enter your move (W/A/S/D): ";
        cin >> move;

        // Update player position based on the move
        switch (move) {
        case 'W':
            if (playerRow > 0 && maze[playerRow - 1][playerCol] != '#') {
                maze[playerRow][playerCol] = '.';
                playerRow--;
            }
            break;
        case 'A':
            if (playerCol > 0 && maze[playerRow][playerCol - 1] != '#') {
                maze[playerRow][playerCol] = '.';
                playerCol--;
            }
            break;
        case 'S':
            if (playerRow < rows - 1 && maze[playerRow + 1][playerCol] != '#') {
                maze[playerRow][playerCol] = '.';
                playerRow++;
            }
            break;
        case 'D':
            if (playerCol < cols - 1 && maze[playerRow][playerCol + 1] != '#') {
                maze[playerRow][playerCol] = '.';
                playerCol++;
            }
            break;
        default:
            break;
        }

        // Check if the player reached the exit ('E')
        if (maze[playerRow][playerCol] == 'E') {
            clearScreen();
            printMaze(maze, playerRow, playerCol);
            cout << "Congratulations! You reached the exit.\n";
            win++;
            break;
        }
    }
}

void Level_2() {

    cout << "\t\t\t\t\t\t\t------LEVEL-02------\t\t\t\t\t\t\t" << endl;
    cout << "Now you have successfully reached level 2" << endl;
    cout << "Press any character to continue";
    _getch();

    cout << endl;
    //Conversation with NPC
    cout << "It's 7 Oct. You have planned a meeting with a renowned native scholar \"Hussein\" who will enlighten you regarding the geography and history of the land" << endl;
    cout << "Listen to him very carefully as his information will help you in your documentary" << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "Me: Assalam-o-alikum, How are you?" << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "Hussein: Wa-alikum asalam ....Brother..how can i be? In midst of all this destruction, my heart is tired, carrying the weight of the chaos and the quiet pain of a people let down by the world." << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "You: Brother have faith in Allah ....Sorry I won't take much time... Can you just tell me more about the geography of the land" << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "Hussein: Well...The major river that has historical significance is the Euphrates. It has played a crucial role in the development of civilizations in the area.";
    cout << "This land is surrounded by water from the east and west and um..well....Israel is in the North as we all already know by now." << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "You: What is the base of the Israel-Palestine conflict?" << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "Hussein: All this started in the 19th and 20th centuries, and then the Balfour Declaration in 1917 aggravated the situation" << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "You: Wait wait what is this Balfour Declaration?" << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << endl;
    cout << "Hussein: The Balfour Declaration was a public statement issued by the British government in 1917 during the First World War ---" << endl;
    cout << "Press any character to continue";
    _getch();
    cout << endl;
    cout << "Amid the conversation, you receive a call from the head office where you are told that Israel has started to bomb residential areas in Gaza " << endl;
    cout << "You are ordered to reach there immediately for an online broadcast " << endl;

    cout << "Press any character to continue";
    _getch();
    cout << endl;
    cout << "In Gaza, you reach a residential building which is recently bombed you can hear screams of helpless people, people running to save their loved ones, some are crying with a corpse in front of them, there is smoke everywhere" << endl;
    cout << "In order to rescue people in the rubble, you need to answer the following Questions correctly: " << endl;
    cout << "Press any character to continue";
    _getch();
    cout << endl;
    // Seed for random number generation
    srand(static_cast<unsigned>(time(0)));

    // Array to store questions and choices
    string questions[5] = {
        "Which river has historical significance?\nA. Euphrates\nB. Nile\nC. Tigris\nD. Amazon\n",
        "Where is Israel located?\nA. South\nB. North\nC. East\nD. West\n",
        "When was the 'Balfour Declaration' announced?\nA. 1990\nB. 1921\nC. 1917\nD. 2000\n",
        "Name a country that borders Gaza?\nA. Egypt\nB. Maldives\nC. Syria\nD. Jordan\n",
        "Which sea borders Gaza?\nA. Pacific Ocean\nB. Read Sea\nC. Dead Sea\nD. Mediterranean Sea\n"
    };
    // Array to store random question indices
    int selectedIndices[3]{};

    // Generate 3 unique random numbers for selecting questions
    for (int i = 0; i < 3; ++i) {
        int randomIndex;
        do {
            randomIndex = rand() % 5; // Assuming there are 5 questions
        } while (!isUnique(selectedIndices, i, randomIndex));

        selectedIndices[i] = randomIndex;
    }

    for (int i = 0; i < 3; ++i) {
        int index = selectedIndices[i];
        cout << questions[index];

        char userAnswer;
        cout << "Your choice (A/B/C/D): ";
        cin >> userAnswer;

        // Check if the user's answer is correct
        if (userAnswer == 'A' || userAnswer == 'a') {
            if (index == 0 || index == 3) {
                correctAnswers2++;
            }
        }
        else if (userAnswer == 'B' || userAnswer == 'b') {
            if (index == 1) {
                correctAnswers2++;
            }
        }
        else if (userAnswer == 'C' || userAnswer == 'c') {
            if (index == 2) {
                correctAnswers2++;
            }
        }
        else if (userAnswer == 'D' || userAnswer == 'd') {
            if (index == 4) {
                correctAnswers2++;
            }
        }
    }

    // Display the result
    cout << "\nYou answered " << correctAnswers2 << " out of 3 questions correctly.\n";

    totalCheckAns += correctAnswers2;
    //checking answers
    if (correctAnswers2 == 0 || correctAnswers2 == 1) {
        cout << "Sorry you have failed the level " << endl;
        cout << "\t\t\t\t\t\t\t\t\t-------------GAME OVER--------------\t\t\t\t\t\t\t\t\t" << endl;
        exit(0);
    }
    if (correctAnswers2 == 3) {
        views += 100000;
        cout << "You currently hold " << views << " views" << endl;
    }
    else if (correctAnswers2 == 2) {
        views += 90000;
        cout << "You currently hold " << views << " views" << endl;
    }
    if (correctAnswers2 >= 2) {
        cout << "Congratulations! You know move onto the next challenge: " << endl;
        cout << "Press any key to continue" << endl;
        _getch();
        cout << endl;
    }

    int counter = 0;
    int save = 0;
    cout << "Now your health is " << health << endl;
    cout << "Now tell me how many people you want to save. Keep in mind that your health will get decremented as you save more people, although your views will be increased" << endl;
    cin >> save;
    cout << "As you have saved " << save << " people, so now your health is decreased to " << health - (4 * save) << " and your views are increased to " << views + (1000 * save) << endl;
    views += (1000 * save);
    health -= (4 * save);
    if (health < 10) {
        cout << "Your health is too little to continue" << endl;
        cout << "| Health: " << health << endl;
        cout << "\t\t\t\t\t\t------LEVEL ENDED.------\t\t\t\t\t\t" << endl;
        gameOver();
        exit(0);
    }
    cout << "Meanwhile, you are saving people you heard your cameraman crying for help but you are unable to see him because of the smoke and dirt " << endl;
    cout << "You have to go through the maze to find him" << endl;
    cout << "Press Enter to start the maze" << endl;
    cin.ignore();  // Clear input buffer
    cin.get(); // Use cin.get to wait for user input

    maze();  // Call the maze function to start the maze

}
//Function for Decision Point
void displayOptions() {
    cout << "Options:\n";
    cout << "A. Prioritize Duty\n";
    cout << "B. Prioritize Humanity\n";
}
//Function for Decision Point
void makeDecision(char decision, int& playerHealth, int& peopleSaved, bool& dilemmaResolved) {
    if (decision == 'A' || decision == 'a') {
        // Prioritize Duty
        cout << "You prioritize your duty and focus on reaching safety and helping your team.\n";
        // Simulate a successful mission
        peopleSaved += 5;
        playerHealth -= 20;
        dilemmaResolved = true;
        // Simulate a random event affecting player health
        int randomEvent = rand() % 3; // 0, 1, or 2
        if (randomEvent == 0) {
            health -= 10;
            cout << "Oh no! You encountered an obstacle. Health -10.\n";
        }
        else {
            cout << "You proceed cautiously.\n";
        }
    }
    else if (decision == 'B' || decision == 'b') {
        // Prioritize Humanity
        cout << "You prioritize humanity and decide to help people in need.\n";

        peopleSaved += 10;
        playerHealth -= 10;
        dilemmaResolved = true;
    }
    else {
        cout << "Invalid decision. Try again.\n";
    }
}
//Function for Decision Point
void handleEvent(int& playerHealth, int& peopleSaved, bool& dilemmaResolved) {
    char decision;
    cout << "Enter your decision (A/B): ";
    cin >> decision;

    makeDecision(decision, playerHealth, peopleSaved, dilemmaResolved);
}



//Level 3 narrative and questions
void Level_3() {
    srand(static_cast<unsigned int>(time(0)));
    int playerHealth = health;
    int peopleSaved = 0;
    bool dilemmaResolved = false;
    cout << "\t\t\t\t\t\t\t----------------LEVEL-03--------------" << endl;
    cout << "Welcome to Level-03..." << endl;
    cout << "Answer the following questions to sucessfully traverse the level" << endl;
    string questions[5] = {
    "When did IDF launch a large ground-scale attack on Gaza?\nA. 28 Ocotber 2023\nB. 7 October 2023\nC. 15 November 2023\nD. 1 Jan 2024\n",
    "Which movement launched an attack on 7th October?\nA. Gaza\nB. Hamas\nC. Al-fatah\nD. Hezbullah\n",
    "How many years has it been since the conflict started?(till 2023)\nA. 65 years\nB. 100 years\nC. 75 years\nD. 20 years\n",
    "What is the solution of Gaza?\nA. Two state solution\nB. Palestinians should be evacuated and the whole area handed over to israel\nC. Israelies should hand over complete area to Palestine\nD. War\n",
    "What should be the role of united nations and security council in this war?\nA. Immediately stop the war\nB. Only help the affectees\nC. Play no mediating role\nD. Stop the war and simultaneously help the affectees\n"
    };
    // Array to store random question indices
    int selectedIndices[3]{};

    // Generate 3 unique random numbers for selecting questions
    for (int i = 0; i < 3; ++i) {
        int randomIndex;
        do {
            randomIndex = rand() % 5; // Assuming there are 5 questions
        } while (!isUnique(selectedIndices, i, randomIndex));

        selectedIndices[i] = randomIndex;
    }

    for (int i = 0; i < 3; ++i) {
        int index = selectedIndices[i];
        cout << questions[index];

        char userAnswer;
        cout << "Your choice (A/B/C/D): ";
        cin >> userAnswer;

        // Check if the user's answer is correct
        if (userAnswer == 'A' || userAnswer == 'a') {
            if (index == 0 || index == 3) {
                correctAnswers3++;
            }
        }
        else if (userAnswer == 'B' || userAnswer == 'b') {
            if (index == 1) {
                correctAnswers3++;
            }
        }
        else if (userAnswer == 'C' || userAnswer == 'c') {
            if (index == 2) {
                correctAnswers3++;
            }
        }
        else if (userAnswer == 'D' || userAnswer == 'd') {
            if (index == 4) {
                correctAnswers3++;
            }
        }
    }

    // Display the result
    cout << "\nYou answered " << correctAnswers3 << " out of 3 questions correctly.\n";
    totalCheckAns += correctAnswers3;

    cout << "Amidst all this chaos...you see humanity in its most horrible phase...\n";
    cout << "It makes you question various stuff\n";
    cout << "You are faced with the dilemma of what comes first - your duty or humanity.\n";
    cout << "You must reach safety and help your team and other people too.\n\n";

    while (playerHealth > 0 && !dilemmaResolved) {
        displayOptions();
        handleEvent(playerHealth, peopleSaved, dilemmaResolved);
    }

    // Check if the player won or lost
    if (playerHealth <= 0) {
        cout << "\nUnfortunately, your health has depleted. You couldn't complete the mission.\n";
    }
    else {
        cout << "\nCongratulations! You successfully resolved the dilemma and saved " << peopleSaved << " people.\n";
    }
    health = playerHealth;
    //Checking answers
    if (correctAnswers3 == 0 || correctAnswers3 == 1) {
        cout << "Sorry you have failed the level " << endl;
        cout << "\t\t\t\t\t\t\t\t\t-------------GAME OVER--------------\t\t\t\t\t\t\t\t\t" << endl;
        exit(0);
    }
    if (correctAnswers3 == 3) {
        views += 100000;
        cout << "You currently hold " << views << " views" << endl;
    }
    else if (correctAnswers3 == 2) {
        views += 90000;
        cout << "You currently hold " << views << " views" << endl;
    }
    if (correctAnswers3 >= 2) {
        cout << "Congratulations! Level Completed! " << endl;
        cout << "Press any key to continue" << endl;
        _getch();
        cout << endl;
    }
}

char maze1[MAZE_SIZE][MAZE_SIZE] = {
    {' ', '#', '#', '#', ' ', '#', '#', '#', '#', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' '},
    {'#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {' ', ' ', ' ', ' ', ' ', ' ', 'D', ' ', ' ', ' '},
    {'#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}
};

void printMaze(int playerRow, int playerCol) {
    system("cls"); // Clear the console screen

    for (int i = 0; i < MAZE_SIZE; ++i) {
        for (int j = 0; j < MAZE_SIZE; ++j) {
            if (i == playerRow && j == playerCol) {
                cout << "P "; // Player position
            }
            else {
                cout << maze1[i][j] << ' ';
            }
        }
        cout << endl;
    }
}

bool navigateMaze() {
    int playerRow = 9; // Starting position at the bottom
    int playerCol = 0; // Starting position on the left

    printMaze(playerRow, playerCol);

    auto start = chrono::steady_clock::now();

    while (1) {
        auto end = chrono::steady_clock::now();
        int elapsedSeconds = chrono::duration_cast<chrono::seconds>(end - start).count();

        if (elapsedSeconds >= 30) {
            cout << "Time's up! You failed to reach the destination in time." << endl;
            return false;
        }

        if (playerRow == 4 && playerCol == 6) {
            cout << "Congratulations! You reached the destination in time. You have helped the doctor reach the ICU." << endl;
            return true;
        }

        char move;
        cout << "Enter your move (W/A/S/D): ";
        cin >> move;

        switch (toupper(move)) {
        case 'W':
            if (playerRow > 0 && maze1[playerRow - 1][playerCol] != '#') {
                --playerRow;
            }
            break;
        case 'A':
            if (playerCol > 0 && maze1[playerRow][playerCol - 1] != '#') {
                --playerCol;
            }
            break;
        case 'S':
            if (playerRow < MAZE_SIZE - 1 && maze1[playerRow + 1][playerCol] != '#') {
                ++playerRow;
            }
            break;
        case 'D':
            if (playerCol < MAZE_SIZE - 1 && maze1[playerRow][playerCol + 1] != '#') {
                ++playerCol;
            }
            break;
        }

        printMaze(playerRow, playerCol);
        cout << "Current Position: Row " << playerRow << ", Column " << playerCol << endl;
        cout << "Time Remaining: " << 30 - elapsedSeconds << " seconds" << endl;

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void Level_4() {
    cout << "                                                           \t" << "-------------LEVEL-04--------------" << endl;
    cout << "You are in a hospital in Gaza . There is meeting scheduled with a renowned Surgeon Dr.Habeel who is going to enlighten you about the current situation" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Me: AOA Doctor, I know you are occupied, but I just want 5 min from your precious time" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Doctor: Yes sure, in fact, I am very obliged to help you. I appreciate your courage to risk your life just to unveil the reality" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Me: Thanks Doctor... But my sacrifice compared to yours is merely a grain in the entire sand. Can you tell me about the health conditions in Gaza?" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Doctor: The Gaza Health Ministry is responsible for healthcare and medical services in Gaza. Since 7 Oct, as a result of continuous Israeli Bombardment, more than 200 medical staff have so far embraced martyrdom " << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Me: I am so sorry... What is your strategy to entertain such a large number of injured?" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Doctor: Most of the hospitals in the area have stopped operating or they are bombed, which has put a lot of pressure on our hospital. There is a lack of medical facilities, no space is left for patients, the mortuary is filled with dead bodies, and a group of 28 premature babies from our hospital have been evacuated to Egypt to receive treatment..... " << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Suddenly, an air strike. You can hear people running for their lives protecting their loved ones." << endl << "You can save them by answering the following MCQs.For each correctly answered MCQ, your health will get incremented by 10. Use this health to save as many people as you can.Keep in mind that by saving people, your views will increase, although your health will get decremented." << endl;
    srand(static_cast<unsigned>(time(0)));

    string questions[5] = {
   "What date is mentioned as the starting point of continuous Israeli bombardment in the text?\nA. 7 Ocotber 2023\nB. 12 October 2023\nC. 11 November 2023\nD. 21 October 2024\n",
   "How many premature babies, out of the group mentioned, were specifically evacuated to Egypt for treatment?\nA. 25\nB. 28\nC. 20\nD. 15\n",
   "According to Dr. Habeel, what is the primary cause of the pressure on their hospital?\nA. Lack of medical facilities\nB. Evacuation of patients\nC. Non-operational hospitals in the area\nD. Continuous Israeli bombardment\n",
   "What challenge does the hospital face in terms of space for patients?\nA. Overcrowded wards\nB. Lack of medical facilities\nC. Bombed infrastructure\nD. Evacuation to other countries\n",
   "Which broadcasting channel is giving full coverage of the current situation?\nA. All\nB. New York times\nC. BBC\nD. Al-Jazeera\n" };

    // Array to store random question indices
    int selectedIndices[3]{};

    // Generate 3 unique random numbers for selecting questions
    for (int i = 0; i < 3; ++i) {
        int randomIndex;
        do {
            randomIndex = rand() % 5; // Assuming there are 5 questions
        } while (!isUnique(selectedIndices, i, randomIndex));

        selectedIndices[i] = randomIndex;
    }

    for (int i = 0; i < 3; ++i) {
        int index = selectedIndices[i];
        cout << questions[index];

        char userAnswer;
        cout << "Your choice (A/B/C/D): ";
        cin >> userAnswer;

        // Check if the user's answer is correct
        if (userAnswer == 'A' || userAnswer == 'a') {
            if (index == 0 || index == 3) {
                correctAnswers4++;
            }
        }
        else if (userAnswer == 'B' || userAnswer == 'b') {
            if (index == 1) {
                correctAnswers4++;
            }
        }
        else if (userAnswer == 'C' || userAnswer == 'c') {
            if (index == 2) {
                correctAnswers4++;
            }
        }
        else if (userAnswer == 'D' || userAnswer == 'd') {
            if (index == 4) {
                correctAnswers4++;
            }
        }
    }

    // Display the result
    cout << "\nYou answered " << correctAnswers4 << " out of 3 questions correctly.\n";
    totalCheckAns += correctAnswers4;
    //Checking answers
    if (correctAnswers4 == 0 || correctAnswers4 == 1) {
        cout << "Sorry you have failed the level " << endl;
        cout << "\t\t\t\t\t\t\t\t\t-------------GAME OVER--------------\t\t\t\t\t\t\t\t\t" << endl;
        exit(0);
    }
    if (correctAnswers4 == 3) {
        views += 100000;
        cout << "You currently hold " << views << " views" << endl;
        cout << "Now moving to the next challenge: " << endl;
    }
    else if (correctAnswers4 == 2) {
        views += 90000;
        cout << "You currently hold " << views << " views" << endl;
        cout << "Now moving to the next challenge: " << endl;
    }

    int save = 0;
    cout << "Now your health is " << health << endl;
    cout << "How many people do you want to save?" << endl;
    cin >> save;
    views += (1000 * save);
    health -= (4 * save);
    if (health < 10) {
        cout << "Your health is too little to continue" << endl;
        cout << "| Health: " << health << endl;
        cout << "\t\t\t\t\t\t------LEVEL ENDED.------\t\t\t\t\t\t" << endl;
        gameOver();
        exit(0);
    }
    cout << "As you have saved " << save << " people, your health is decreased to " << health << " and your views are increased to " << views << endl;
    cout << "Press any key to continue" << endl;
    _getch();
    cout << "As you were saving people, all at once you saw Dr.Habeel who was fine as he managed to cover himself under the table. Now you have to help him reach the ICU in just 30 seconds by going through a maze. Keep in mind that if you fail, many innocent patients will die." << endl;
    cin.ignore();  // Clear input buffer
    cin.get(); // Use cin.get to wait for user input
    // Navigate the maze
    mazeCompleted = navigateMaze();

}
void Level_5() {
    char ans, megaANS;
    cout << "                                          ------------------LEVEL-05-------------------" << endl;
    cout << "Welcome to the last level. Your task is to upload a social media post by answering questions question correctly" << endl;
    srand(static_cast<unsigned int>(time(0)));
    int playerHealth = health;

    string questions[5] = {
    "Who was recently named \"Man of the year\" ?\nA. Motaz Azaiza\nB. Abdul Ahad \nC. Abdullah\nD. None\n",
    "When was the global strike for Plaestine conducted?\nA. 20 December 2023\nB. 11 December 2023\nC. 11 November 2023\nD. 30 November 2023\n",
    "Which village has been attacked a lot?\nA. Rafah\nB. Gaza City\nC. Khan Younis\nD. Deir el-Balah\n",
    "How many votes were in favour of ceasefire in Gaza?\nA. 153\nB. 80\nC. 10\nD. 100\n",
    "Which of the following brands should be boycotted to show solidarity with Palestine?\nA. KFC\nB. Adidas\nC. Starbucks\nD. All\n"
    };
    // Array to store random question indices
    int selectedIndices[3]{};

    // Generate 3 unique random numbers for selecting questions
    for (int i = 0; i < 3; ++i) {
        int randomIndex;
        do {
            randomIndex = rand() % 5; // Assuming there are 5 questions
        } while (!isUnique(selectedIndices, i, randomIndex));

        selectedIndices[i] = randomIndex;
    }

    for (int i = 0; i < 3; ++i) {
        int index = selectedIndices[i];
        cout << questions[index];

        char userAnswer;
        cout << "Your choice (A/B/C/D): ";
        cin >> userAnswer;

        // Check if the user's answer is correct
        if (userAnswer == 'A' || userAnswer == 'a') {
            if (index == 0 || index == 3) {
                correctAnswers5++;
            }
        }
        else if (userAnswer == 'B' || userAnswer == 'b') {
            if (index == 1) {
                correctAnswers5++;
            }
        }
        else if (userAnswer == 'C' || userAnswer == 'c') {
            if (index == 2) {
                correctAnswers5++;
            }
        }
        else if (userAnswer == 'D' || userAnswer == 'd') {
            if (index == 4) {
                correctAnswers5++;
            }
        }
    }

    // Display the result
    cout << "\nYou answered " << correctAnswers5 << " out of 3 questions correctly.\n";

    if (correctAnswers5 == 0 || correctAnswers5 == 1) {
        cout << "Sorry you have failed the level " << endl;
        cout << "\t\t\t\t\t\t\t\t\t-------------GAME OVER--------------\t\t\t\t\t\t\t\t\t" << endl;
        exit(0);
    }
    if (correctAnswers5 == 3) {
        views += 100000;
        cout << "You currently hold " << views << " views" << endl;
    }
    else if (correctAnswers5 == 2) {
        views += 90000;
        cout << "You currently hold " << views << " views" << endl;
    }

    if (views < 450000 || totalCheckAns < 10) {
        cout << "Your are currently unable to upload the post due to meagre resources" << endl;
        cout << "Would you" << endl << "A.like to continue by answering a mega question ? " << endl << "OR" << endl << "B.Would you like to continue anyway...(this will decrase your health by a large factor)" << endl;
        cin >> ans;
        if (ans == 'a' || ans == 'A') {
            cout << "Here is your mega question:" << endl;
            cout << "Press any key to continue";
            _getch();
            cout << endl;
            cout << "How many deaths have occured thus far?(approximately)\nA. 10 000\nB. 20 000\nC. 50 000\nD. 5000";
            cin >> megaANS;
            if (megaANS == 'B') {
                cout << "Correct answer!" << endl;
                views += 500;
                cout << "Views: " << views << " |Player health: " << health << endl;
                cout << "Press any key to continue";
                _getch();
                cout << endl;
            }
            if (megaANS == 'A' || megaANS == 'C' || megaANS == 'D') {
                cout << "Wrong answer. You fail the level" << endl;
                gameOver();
                exit(0);
            }
        }if (ans == 'B' || ans == 'b') {
            health -= health - (2 * (rand() % 10));
        }
        if (health < 45) {
            cout << "Your health is too little to continue" << endl;
            cout << "You have failed the level" << endl;
            cout << "\t\t\t\t\t\t\t\t---------------------GAME OVER-----------------------" << endl;
            exit(0);
        }
    }
    cout << "Now you are able to upload a social media post" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "\t\t\t\t\t\t---------GAZA----------" << endl;
    cout << "What you people see on the screens...behind the screens the situation is totally diferent. What we imagine is nothing compared to what is actually going on" << endl;
    cout << "This beautiful place and the beautiful poeple living here have become targets and have been suffering for 75 years...it is enough to make even the coldest hearts ache" << endl;
    cout << "Would you and I have been able to show this level of Iman? Seeing our own families die infront of our very eyes yet still staying strong is not something everyone is capable of" << endl;
    cout << "These people have all lost hope in humanity as no one has helped them as of yet" << endl << "I request you all through this post to do your part in helping out" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Due to the post people all over the world hold processions and stage protests" << endl;
    cout << "Due to which the forces inside Gaza are forced to withdraw " << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "Amidst all this, charity is also being collected and enough has been collected which will help in the reconstruction and rehabilitation of the people" << endl;
    cout << "Other muslim counries have also sent aid" << endl;
    cout << "Press any key to continue";
    _getch();
    cout << endl;
    cout << "You have sucessfully completed your game and your mission" << endl;
    cout << "\t\t\t\t\t\t-----------------CONGRATULATIONS-------------------" << endl;
    exit(0);

}