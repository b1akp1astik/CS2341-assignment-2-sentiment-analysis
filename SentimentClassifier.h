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
#include <iomanip>

class SentimentClassifier
{

private:
    std::vector<DSString> stopWords; // vector of stop words
    std::vector<DSString> fileInput; // vector to hold external files line by line
    std::vector<Tweet> tweets;       // vector to hold full tweets
    std::vector<Tweet> truths;       // vector to hold the full tweet truths
    std::vector<Word> words;         // vector of words present in all tweet train data

public:
    // default constructor
    SentimentClassifier();

    // training function
    void train(DSString);
    // predict sentiment of tweets function
    void predict(DSString);
    // function that compares predictions with truths and evaluates accuracy
    void evaluatePredictions(DSString, DSString, DSString);
    // function to create vector of tweets from fileInput
    void createTweets();
    // function to create vector of tweet truths
    void createTweetTruths();
    // function to read file inputs
    void readFile(DSString);
    // function to create file holding predictions
    void writeToFilePredictions(DSString);
    // function to create file holding evaluation of predictions
    void writeToFileEvaluation(DSString, float);
    // testing function that prints tweets and their words with my predictions and the truths
    void writeToFileTweetCheck();
    // testing function that prints each word in word vector and their sentiments and counts
    void wordChecker();
};

#endif
