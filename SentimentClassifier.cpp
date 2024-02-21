#include "SentimentClassifier.h"

SentimentClassifier::SentimentClassifier()
{
}

// TODO: implement ability to read input file, break into tweets then words, evaluate sentiment of words
void SentimentClassifier::train(DSString testFile)
{
    readFile(testFile);
}

void SentimentClassifier::predict()
{
}

void SentimentClassifier::evaluatePredictions()
{
}

void SentimentClassifier::createTweets(){
    for(size_t i = 1; i < fileInput.size(); i++){
        tweets.push_back(fileInput.at(i));
        tweets.at(i).tokenizeWords();
    }

}

void SentimentClassifier::readFile(DSString fileName){
    std::ifstream in;
    std::string row;
    std::string file = fileName.string();
    fileInput.clear();

    // opens external file to input stream
    in.open(file);

    // checks if file opened succesffully
    if (!in.is_open())
    {
        std::cout << "Error reading file\n";
    }
    // saves input file line by line to string row and converts to DSString vector
    while (getline(in, row))
    {
        fileInput.push_back(row);
    }

    // closes input file
    in.close();

}