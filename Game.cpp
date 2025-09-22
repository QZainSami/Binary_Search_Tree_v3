#include "Game.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>

using namespace std;

TreeAdventureGame::TreeAdventureGame() : score(0), level(1), lives(3), gamesPlayed(0), totalScore(0) {
    rng.seed(std::chrono::steady_clock::now().time_since_epoch().count());
}

// void TreeAdventureGame::clearScreen() {
//     #ifdef _WIN32
//         system("cls");
//     #else
//         system("clear");
//     #endif
// }

void TreeAdventureGame::waitForEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

void TreeAdventureGame::startGame() {
    system("cls");
    cout << "========================================" << endl;
    cout << "     BINARY TREE ADVENTURE GAME     " << endl;
    cout << "========================================" << endl;
    cout << "   Welcome to the world of trees!      " << endl;
    cout << "========================================" << endl;

    // waitForEnter();
    showMainMenu();
}

void TreeAdventureGame::showMainMenu() {
    int choice;

    while (true) {
        system("cls");
        cout << "\n === BINARY TREE ADVENTURE MENU === \n" << endl;
        cout << "Current Stats: Score: " << score << " | Level: " << level << " | Lives: " << lives << endl;
        cout << "----------------------------------------" << endl;
        cout << "1.  Number Guessing Game (BST)" << endl;
        cout << "2.  Tree Building Challenge" << endl;
        cout << "3.  Tree Traversal Quiz" << endl;
        cout << "4.  Search Mission" << endl;
        cout << "5.  View Game Statistics" << endl;
        cout << "6.  Instructions" << endl;
        cout << "7.  Reset Progress" << endl;
        cout << "8.  Exit Game" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Choose your adventure (1-8): ";

        cin >> choice;

        switch (choice) {
            case 1:
                playNumberGuessingGame();
                break;
            case 2:
                playTreeBuildingChallenge();
                break;
            case 3:
                playTraversalQuiz();
                break;
            case 4:
                playSearchMission();
                break;
            case 5:
                displayGameStats();
                break;
            case 6:
                displayInstructions();
                break;
            case 7:
                resetGame();
                break;
            case 8:
                cout << "\nThanks for playing Binary Tree Adventure!" << endl;
                cout << "Final Score: " << totalScore << endl;
                return;
            default:
                cout << "Invalid choice! Please try again." << endl;
                waitForEnter();
        }
    }
}

void TreeAdventureGame::playNumberGuessingGame() {
    system("cls");
    cout << "\n === NUMBER GUESSING GAME === \n" << endl;
    cout << "I'm thinking of numbers between 1 and 100!" << endl;
    cout << "Find them using the power of Binary Search Tree!" << endl;

    // Generate secret numbers
    IntList secretNumbers = generateRandomNumbers(5 + level, 1, 100);
    BinarySearchTree<int> secretTree;

    for (int i = 0; i < secretNumbers.getSize(); i++) {
        secretTree.insert(secretNumbers.get(i));
    }

    cout << "\nI've hidden " << secretNumbers.getSize() << " numbers in my BST!" << endl;
    cout << "You have " << lives << " lives remaining." << endl;

    int found = 0;
    int attempts = 0;
    int maxAttempts = secretNumbers.getSize() * 2;

    while (found < secretNumbers.getSize() && lives > 0 && attempts < maxAttempts) {
        int guess;
        cout << "\nEnter your guess (1-100): ";
        cin >> guess;
        attempts++;

        if (secretTree.search(guess)) {
            cout << " FOUND! " << guess << " was in the tree!" << endl;
            found++;
            updateScore(10 * level);

            // Remove from our tracking
            secretTree.remove(guess);
        } else {
            cout << " " << guess << " is not in the tree." << endl;
            lives--;

            if (lives > 0) {
                cout << "Lives remaining: " << lives << endl;
            }
        }

        if (found < secretNumbers.getSize()) {
            cout << "Numbers found: " << found << "/" << secretNumbers.getSize() << endl;
        }
    }

    if (found == secretNumbers.getSize()) {
        cout << "\n VICTORY! You found all numbers!" << endl;
        updateScore(50 * level);
        level++;
    } else {
        cout << "\n Game Over! You ran out of " << (lives == 0 ? "lives" : "attempts") << "!" << endl;
        cout << "The hidden numbers were: ";
        for (int i = 0; i < secretNumbers.getSize(); i++) {
            cout << secretNumbers.get(i) << " ";
        }
        cout << endl;
    }

    gamesPlayed++;
    waitForEnter();
}

void TreeAdventureGame::playTreeBuildingChallenge() {
    system("cls");
    cout << "\n === TREE BUILDING CHALLENGE === \n" << endl;

    gameTree.clear();
    IntList numbers = generateRandomNumbers(7, 1, 50);

    cout << "Build a BST with these numbers: ";
    for (int i = 0; i < numbers.getSize(); i++) {
        cout << numbers.get(i) << " ";
    }
    cout << endl;

    cout << "\nInsert them one by one. I'll show you the tree structure!" << endl;

    for (int i = 0; i < numbers.getSize(); i++) {
        cout << "\nInserting: " << numbers.get(i) << endl;
        gameTree.insert(numbers.get(i));
        gameTree.printTree();

        if (i < numbers.getSize() - 1) {
            waitForEnter();
        }
    }

    cout << "\n Tree building complete!" << endl;
    cout << "Final tree height: " << gameTree.height() << endl;
    cout << "Total nodes: " << gameTree.countNodes() << endl;

    updateScore(20 * level);
    gamesPlayed++;
    waitForEnter();
}

void TreeAdventureGame::playTraversalQuiz() {
    system("cls");
    cout << "\n === TREE TRAVERSAL QUIZ === \n" << endl;

    gameTree.clear();
    IntList numbers = generateRandomNumbers(6, 1, 30);

    for (int i = 0; i < numbers.getSize(); i++) {
        gameTree.insert(numbers.get(i));
    }

    cout << "Here's a Binary Search Tree:" << endl;
    gameTree.printTree();

    DynamicArray<int> inorder = gameTree.inorderTraversal();
    DynamicArray<int> preorder = gameTree.preorderTraversal();
    DynamicArray<int> postorder = gameTree.postorderTraversal();

    cout << "\n TRAVERSAL CHALLENGE!" << endl;
    cout << "Can you predict the traversals?" << endl;

    int traversalChoice;
    cout << "\nWhich traversal would you like to be quizzed on?" << endl;
    cout << "1. Inorder (Left-Root-Right)" << endl;
    cout << "2. Preorder (Root-Left-Right)" << endl;
    cout << "3. Postorder (Left-Right-Root)" << endl;
    cout << "Choose (1-3): ";
    cin >> traversalChoice;

    DynamicArray<int> correctAnswer;
    std::string traversalName;

    switch (traversalChoice) {
        case 1:
            correctAnswer = inorder;
            traversalName = "Inorder";
            break;
        case 2:
            correctAnswer = preorder;
            traversalName = "Preorder";
            break;
        case 3:
            correctAnswer = postorder;
            traversalName = "Postorder";
            break;
        default:
            correctAnswer = inorder;
            traversalName = "Inorder";
    }

    cout << "\nEnter the " << traversalName << " traversal sequence:" << endl;
    cout << "Enter " << correctAnswer.getSize() << " numbers separated by spaces: ";

    DynamicArray<int> userAnswer;
    for (int i = 0; i < correctAnswer.getSize(); i++) {
        int val;
        cin >> val;
        userAnswer.push_back(val);
    }

    if (validateTraversalAnswer(correctAnswer, &userAnswer[0], correctAnswer.getSize())) {
        cout << "\n CORRECT! Excellent work!" << endl;
        updateScore(30 * level);
    } else {
        cout << "\n Incorrect! The correct " << traversalName << " traversal is: ";
        for (int i = 0; i < correctAnswer.getSize(); i++) {
            cout << correctAnswer[i] << " ";
        }
        cout << endl;
        lives--;
    }

    gamesPlayed++;
    waitForEnter();
}

void TreeAdventureGame::playSearchMission() {
    system("cls");
    cout << "\n === SEARCH MISSION === \n" << endl;

    // Build a tree with known elements
    gameTree.clear();
    IntList numbers = generateRandomNumbers(10, 1, 50);

    for (int i = 0; i < numbers.getSize(); i++) {
        gameTree.insert(numbers.get(i));
    }

    cout << "A secret tree has been created!" << endl;
    cout << "Your mission: Find specific numbers in the tree!" << endl;
    gameTree.printTree();

    // Select some numbers to search for (mix of existing and non-existing)
    IntList searchTargets;

    // Add some existing numbers
    for (int i = 0; i < 3 && i < numbers.getSize(); i++) {
        searchTargets.push_back(numbers.get(i));
    }

    // Add some random numbers that might not exist
    IntList randomTargets = generateRandomNumbers(2, 1, 50);
    for (int i = 0; i < randomTargets.getSize(); i++) {
        searchTargets.push_back(randomTargets.get(i));
    }

    searchTargets.shuffle();

    int correctSearches = 0;

    cout << "\n SEARCH CHALLENGE!" << endl;
    for (int i = 0; i < searchTargets.getSize(); i++) {
        int target = searchTargets.get(i);
        char answer;
        cout << "\nIs " << target << " in the tree? (y/n): ";
        cin >> answer;

        bool userSaysYes = (answer == 'y' || answer == 'Y');
        bool actuallyExists = gameTree.search(target);

        if (userSaysYes == actuallyExists) {
            cout << " Correct!" << endl;
            correctSearches++;
            updateScore(15);
        } else {
            cout << " Wrong! " << target;
            if (actuallyExists) {
                cout << " IS in the tree." << endl;
            } else {
                cout << " is NOT in the tree." << endl;
            }
        }
    }

    cout << "\n Search Mission Complete!" << endl;
    cout << "You got " << correctSearches << "/" << searchTargets.getSize() << " searches correct!" << endl;

    if (correctSearches == searchTargets.getSize()) {
        cout << " PERFECT SCORE! Bonus points awarded!" << endl;
        updateScore(50);
    }

    gamesPlayed++;
    waitForEnter();
}

IntList TreeAdventureGame::generateRandomNumbers(int count, int min, int max) {
    IntList numbers;
    std::uniform_int_distribution<int> dist(min, max);

    while (numbers.getSize() < count) {
        int num = dist(rng);
        // Avoid duplicates
        if (!numbers.contains(num)) {
            numbers.push_back(num);
        }
    }

    return numbers;
}

bool TreeAdventureGame::validateTraversalAnswer(const DynamicArray<int>& correct, int* user, int userSize) {
    if (correct.getSize() != userSize) {
        return false;
    }

    for (int i = 0; i < correct.getSize(); i++) {
        if (correct[i] != user[i]) {
            return false;
        }
    }

    return true;
}

void TreeAdventureGame::updateScore(int points) {
    score += points;
    totalScore += points;
    cout << " +" << points << " points! Total: " << score << endl;
}

void TreeAdventureGame::displayGameStats() {
    system("cls");
    cout << "\n === GAME STATISTICS === \n" << endl;
    cout << "Current Session:" << endl;
    cout << "  Score: " << score << endl;
    cout << "  Level: " << level << endl;
    cout << "  Lives: " << lives << endl;
    cout << "\nOverall Progress:" << endl;
    cout << "  Total Score: " << totalScore << endl;
    cout << "  Games Played: " << gamesPlayed << endl;

    if (gamesPlayed > 0) {
        cout << "  Average Score: " << (totalScore / gamesPlayed) << endl;
    }

    waitForEnter();
}

void TreeAdventureGame::displayInstructions() {
    system("cls");
    cout << "\n === GAME INSTRUCTIONS === \n" << endl;
    cout << " BINARY TREE ADVENTURE GAME " << endl;
    cout << "Learn Data Structures while having fun!\n" << endl;

    cout << " NUMBER GUESSING GAME:" << endl;
    cout << "   . Find hidden numbers in a Binary Search Tree" << endl;
    cout << "   . Use your knowledge of BST properties" << endl;
    cout << "   . Limited lives - guess wisely!\n" << endl;

    cout << " TREE BUILDING CHALLENGE:" << endl;
    cout << "   . Watch as a BST is built step by step" << endl;
    cout << "   . Learn insertion process visually" << endl;
    cout << "   . Understand tree structure\n" << endl;

    cout << " TREE TRAVERSAL QUIZ:" << endl;
    cout << "   . Test your knowledge of tree traversals" << endl;
    cout << "   . Inorder, Preorder, and Postorder" << endl;
    cout << "   . Predict traversal sequences\n" << endl;

    cout << " SEARCH MISSION:" << endl;
    cout << "   . Practice searching in Binary Search Trees" << endl;
    cout << "   . Identify if numbers exist in the tree" << endl;
    cout << "   . Perfect your search skills\n" << endl;

    cout << " TIPS:" << endl;
    cout << "   . BST Property: Left < Root < Right" << endl;
    cout << "   . Inorder traversal gives sorted sequence" << endl;
    cout << "   . Higher levels = more challenging games" << endl;
    cout << "   . Earn points to increase your score!" << endl;

    waitForEnter();
}

void TreeAdventureGame::resetGame() {
    system("cls");
    cout << "\n === RESET PROGRESS === \n" << endl;

    char confirm;
    cout << "Are you sure you want to reset your progress? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        score = 0;
        level = 1;
        lives = 3;
        cout << "\n Progress reset successfully!" << endl;
        cout << "Starting fresh adventure!" << endl;
    } else {
        cout << "\n Reset cancelled." << endl;
    }
    
    waitForEnter();
}