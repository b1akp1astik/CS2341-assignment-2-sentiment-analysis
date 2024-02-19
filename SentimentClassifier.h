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

    void train();

    void predict();

    void evaluatePredictions();
};

#endif
