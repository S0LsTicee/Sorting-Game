#include "SortGame.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;
SortGame::SortGame() {
    numDiffElms = 2;
    capacity = 4;
    numEmptyBins = 1;
    for (int i = 0; i < numDiffElms; i++) {
        vector<int> row;
        for (int j= 0; j < capacity; j++) {
            row.push_back(i+1);
        }
        bins.push_back(row);
    }
    for (int i = 0; i < numEmptyBins; ++i) {
        vector<int> EmptyBinRow;
        bins.push_back(EmptyBinRow);
    }
}
SortGame::SortGame(int numDiffElms, int capacity, int numEmptyBins) {
    if (numDiffElms < 1) {
        numDiffElms = 1;
    }
    if (capacity < 2) {
        capacity = 2;
    }
    if (numEmptyBins < 1) {
        numEmptyBins = 1;
    }
    this->numDiffElms = numDiffElms;
    this->capacity = capacity;
    this->numEmptyBins = numEmptyBins;
    for (int i = 0; i < numDiffElms; i++) {
        vector<int> row(capacity, i+1);
        bins.push_back(row);
    }
    for (int i = 0; i < numEmptyBins; i++) {
        vector<int> EmptyBinRow;
        bins.push_back(EmptyBinRow);
    }
    randomize();
}
SortGame::SortGame(vector<vector<int>> binData, int numEmptyBins):SortGame(numDiffElms, capacity, numEmptyBins) {
    for (int i = 0; i < numEmptyBins; i++) {
        vector<int> emptyRow;
        bins.push_back(emptyRow);
    }
    numDiffElms = binData.size();
    capacity = binData[0].size();
    this->numEmptyBins = numEmptyBins;
    bins = binData;
    for (int i = 0; i < numEmptyBins; i++) {
        vector<int> EmptyBin;
        bins.push_back(EmptyBin);
    }
    randomize();
}
void SortGame::randomize() {
    vector<int> tempt;
    for (int i = 0; i < numDiffElms; i++) {
        for (int j = 0; j < capacity; j++) {
            tempt.push_back(bins[i][j]);
        }
    }
    int currLastIdx = tempt.size()-1;
    while (currLastIdx > 0) {
        int randIdx = rand() % (currLastIdx + 1);
        swap(tempt[randIdx], tempt[currLastIdx]);
        currLastIdx --;
    }
    int idx = 0;
    for (int i = 0; i < numDiffElms; i++) {
        for (int j = 0; j < capacity; j++) {
            bins[i][j] = tempt[idx++];
        }
    }
}
void SortGame::display() const {
    string shapes[] = {
        "\u2b24",
        "\u2b1f",
        "\u25fc",
        "\u272f",
        "\u2665",
        "\u25b2",
    };
    int shapes_size = sizeof(shapes) / sizeof(shapes[0]);
    vector<string> colorShapeMap(numDiffElms);
    int colorCode = 31;
    for (int i = 0; i < numDiffElms; i++) {
        colorShapeMap[i] = "\033[" + to_string(colorCode) + "m" + shapes[i % shapes_size] + "\033[0m";
        colorCode++;
    }
    for(int j = capacity - 1; j >= 0; j--) {
        for (int i = 0; i < bins.size(); i++) {
            if (j < bins[i].size()) {
                cout<<"|  "<<colorShapeMap[bins[i][j]-1]<<" |";
            }
            else{
                cout<<"|    |";
            }
            if (i < bins.size() - 1) {
                cout<<"    ";
            }
            cout<<endl;
        }
        for (int i = 0; i < bins.size(); i++) {
            cout<<"+----+";
            if (i < bins.size() - 1) {
                cout<<"    ";
            }
        }
        cout<<endl;
        for (int i = 0; i < bins.size(); i++) {
            cout<<"  Bin"<<i+1;
            if (i < bins.size() - 1) {
                cout<<"    ";
            }
        }
        cout<<endl;
    }
}
bool SortGame::move (vector<vector<int>>& binBalls, int& numBinsFinished) {
    int moveOut, moveIn;
    cin>>moveOut>>moveIn;
    if (moveOut == -1 && moveIn == -1) {
        return false;
    }
    moveOut -= 1;
    moveIn -= 1;
    if ((moveOut < 0 || moveOut > bins.size()) || (moveIn < 0 || moveIn > bins.size())) {
        cout<<"Wrong bin number.";
        return true;
    }
    if (bins[moveOut].empty()) {
        cout<<"The move out bin is empty.";
        return true;
    }
    int topOut = bins[moveOut].back();
    int topIn = (bins[moveIn].empty()) ? -1 : bins[moveIn].back();
    if (!bins[moveIn].empty() && topIn != topOut) {
        cout<<"Not match.";
        return true;
    }
    int countSame = 0;
    for (int i = bins[moveOut].size() - 1; i >= 0; i--) {
        if (bins[moveOut][i] == topOut) {
            countSame ++;
        }
        else {break;}
    }
    int slots = binBalls[moveIn][(int*)topOut - 1];
    if ((slots + countSame) > capacity) {
        cout<<"The move in bin has no sufficient slots";
        return true;
    }
    for (int i = 0; i < countSame; i++) {
        bins[moveOut].pop_back();
        bins[moveIn].push_back(topOut);
    }
    binBalls[moveOut][(int*)topOut - 1] -= countSame;
    if (topIn != -1) {
        binBalls[moveIn][(int*)topIn - 1] += countSame;
    }
    else {
        binBalls[moveIn][(int*)topOut - 1] = countSame;
    }
    if (binBalls[moveIn][(int*)topOut - 1] == capacity) {
        numBinsFinished ++;
    }
    display();
    return true;
}
void SortGame::play() {
        display();
    vector<vector<int>> binBalls;
    for (int i = 0; i < bins.size(); i++) {
        vector<int> row (numDiffElms, 0);
        binBalls.push_back(row);
    }
    int numBinsFinished = 0;
    for (int i = 0; i < bins.size(); i++) {
        for (int j = 0; j < bins[i].size(); j++) {
            binBalls[i][bins[i][j]-1] ++;
            if (binBalls[i][bins[i][j]-1] == capacity) {
                numBinsFinished ++;
            }
        }
    }
    int moves = 0;
    bool bContinue = true;
    while (bContinue && numBinsFinished < numDiffElms) {
        moves ++;
        cout<<"Move "<<moves<<": "<<endl;
        bContinue = move(binBalls, numBinsFinished);
    }
    if (numBinsFinished == numDiffElms) {
        cout<<"Congratulations! You finished the game in "<<moves<<" moves."<<endl;
    }
}