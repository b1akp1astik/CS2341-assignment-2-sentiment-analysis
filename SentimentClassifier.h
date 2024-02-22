#ifndef SENTIMENTCLASSIFIER_H
#define SENTIMENTCLASSIFIER_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include "DSString.h"
#include "Tweet.h"
#include "Word.h"

class SentimentClassifier
{

private:
    std::vector<DSString> fileInput;
    std::vector<Tweet> tweets;
    std::vector<Word> words;
    std::vector<DSString> theWords;
public:
    SentimentClassifier();

    // TODO: train must take CLI for train data file name
    void train(DSString);
    // TODO: predict must take 2 CLI for test data file names
    // 1.Test Data, 2. Sentiement Data
    void predict(DSString);
    // TODO: evaluate must take 2 CLI for output files
    // 1. Classifier results, 2. classifier accuracy and errors
    void evaluatePredictions();
    //function to create vector of tweets from fileInput
    void createTweets();
    //function to read file inputs
    void readFile(DSString);

    void writeToFile(DSString);
};

#endif
