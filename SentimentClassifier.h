#ifndef SENTIMENTCLASSIFIER_H
#define SENTIMENTCLASSIFIER_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include "DSString.h"
#include "Tweet.h"

class SentimentClassifier
{

private:
public:
    SentimentClassifier();

    // TODO: train must take CLI for train data file name
    void train();
    // TODO: predict must take 2 CLI for test data file names
    // 1.Test Data, 2. Sentiement Data
    void predict();
    // TODO: evaluate must take 2 CLI for output files
    // 1. Classifier results, 2. classifier accuracy and errors
    void evaluatePredictions();
};

#endif
