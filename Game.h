#ifndef GAME_H
#define GAME_H

#include "BinaryTree.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <chrono>
#include <string>

// Simple linked list for storing integers
struct IntNode {
    int data;
    IntNode* next;
    IntNode(int value) : data(value), next(nullptr) {}
};

class IntList {
private:
    IntNode* head;
    int size;

public:
    IntList() : head(nullptr), size(0) {}

    ~IntList() {
        clear();
    }

    void push_back(int value) {
        IntNode* newNode = new IntNode(value);
        if (head == nullptr) {
            head = newNode;
        } else {
            IntNode* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }

    int get(int index) const {
        IntNode* current = head;
        for (int i = 0; i < index && current != nullptr; i++) {
            current = current->next;
        }
        return current ? current->data : 0;
    }

    int getSize() const { return size; }

    bool contains(int value) const {
        IntNode* current = head;
        while (current != nullptr) {
            if (current->data == value) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void clear() {
        while (head != nullptr) {
            IntNode* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }

    void shuffle() {
        if (size <= 1) return;

        // Convert to array for shuffling
        int* arr = new int[size];
        IntNode* current = head;
        for (int i = 0; i < size; i++) {
            arr[i] = current->data;
            current = current->next;
        }

        // Simple shuffle algorithm
        for (int i = size - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            std::swap(arr[i], arr[j]);
        }

        // Rebuild list
        clear();
        for (int i = 0; i < size; i++) {
            push_back(arr[i]);
        }

        delete[] arr;
    }
};

class TreeAdventureGame {
private:
    BinarySearchTree<int> gameTree;
    int score;
    int level;
    int lives;
    std::mt19937 rng;

    // Game statistics
    int gamesPlayed;
    int totalScore;

public:
    TreeAdventureGame();

    // Main game functions
    void startGame();
    void showMainMenu();
    void playNumberGuessingGame();
    void playTreeBuildingChallenge();
    void playTraversalQuiz();
    void playSearchMission();

    // Utility functions
    void displayGameStats();
    void displayInstructions();
    void clearScreen();
    void waitForEnter();
    IntList generateRandomNumbers(int count, int min, int max);

    // Game mechanics
    bool validateTraversalAnswer(const DynamicArray<int>& correct, int* user, int userSize);
    void updateScore(int points);
    void resetGame();
};

#endif // GAME_H