#include "SentimentClassifier.h"

SentimentClassifier::SentimentClassifier()
{
}

// TODO: implement ability to read input file, break into tweets then words, evaluate sentiment of words
void SentimentClassifier::train(DSString testFile)
{
    readFile(testFile);
    createTweets();
    size_t index;
    for (size_t i = 0; i < tweets.size(); i++)
    {
        for (size_t j = 0; j < tweets.at(i).getWordCount(); j++)
        {
            auto it = std::find(words.begin(), words.end(), tweets.at(i).getWordAt(j));
            index = std::distance(words.begin(), it);
            if (it != words.end())
            {
                words.at(index)++;
                if (tweets.at(i).isGood())
                {
                    words.at(index).plusGood();
                }
                else
                {
                    words.at(index).plusBad();
                }
            }
            else
            {
                words.push_back(tweets.at(i).getWordAt(j));
                if (tweets.at(i).isGood())
                {
                    words.back().plusGood();
                }
                else
                {
                    words.back().plusBad();
                }
            }
        }
    }

    for (size_t i = 0; i < words.size(); i++)
    {
        words.at(i).setSentiment();
    }
    std::sort(words.begin(), words.end());
    // std::cout << words.size() << std::endl;

    // std::ofstream out;

    // out.open("words.txt");

    // if (!out.is_open())
    // {
    //     std::cout << "Error opening file\n";
    // }
    // out << words.size() << " words across " << tweets.size() << " tweets\n";
    // for(size_t i = 0; i < words.size(); i++){
    //     words.at(i).setSentiment();
    //     out << "\"" << words.at(i).getWord() << "\" appeared " << words.at(i).getCount() << " times. Sentiment is: " << words.at(i).getSentiment() << "\n";
    // }
}

void SentimentClassifier::predict(DSString testFile)
{ // TODO: Implement predict
    readFile(testFile);
    createTweets();
    size_t index = 0;
    for (size_t i = 0; i < tweets.size(); i++)
    {
        size_t goodCounter = 0;
        size_t badCounter = 0;
        for (size_t j = 0; j < tweets.at(i).getWordCount(); j++)
        {
            auto it = std::find(words.begin(), words.end(), tweets.at(i).getWordAt(j));
            index = std::distance(words.begin(), it);
            if (it != words.end())
            {
                if (words.at(index).getSentiment() == 4)
                {
                    goodCounter++;
                }
                else
                {
                    badCounter++;
                }
            }
        }
        if (goodCounter > badCounter)
        {
            tweets.at(i).setSentiment("4");
        }
        else
        {
            tweets.at(i).setSentiment("0");
        }
    }
}

void SentimentClassifier::evaluatePredictions(DSString evalFile, DSString outFile1, DSString outFile2)
{
    readFile(evalFile);
    createTweetTruths();
    writeToFilePredictions(outFile1);
    float correctCounter = tweets.size();
    std::sort(tweets.begin(), tweets.end());
    std::sort(truths.begin(), truths.end());
    for (size_t i = 0; i < tweets.size(); i++)
    {
        if ((tweets.at(i).getID() == truths.at(i).getID()) && tweets.at(i).getSentiment() != truths.at(i).getSentiment())
        {
            --correctCounter;
        }
    }
    float accuracy = correctCounter / tweets.size();
    writeToFileEvaluation(outFile2, accuracy);
}

void SentimentClassifier::createTweets()
{
    tweets.clear();
    for (size_t i = 1; i < fileInput.size(); i++)
    {
        tweets.push_back(fileInput.at(i));
        tweets.at(i - 1).tokenizeWords();
    }
}

void SentimentClassifier::createTweetTruths()
{
    truths.clear();
    for (size_t i = 1; i < fileInput.size(); i++)
    {
        truths.push_back(fileInput.at(i));
    }
}

void SentimentClassifier::readFile(DSString fileName)
{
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

void SentimentClassifier::writeToFilePredictions(DSString fileName)
{
    std::ofstream out;
    std::string file = fileName.string();

    out.open(file);

    if (!out.is_open())
    {
        std::cout << "Error opening file\n";
    }

    out << "Sentiment,id\n";
    for (size_t i = 0; i < tweets.size(); i++)
    {
        out << tweets.at(i).getSentiment() << "," << tweets.at(i).getID() << "\n";
    }
    out.close();
}

void SentimentClassifier::writeToFileEvaluation(DSString fileName, float accuracy)
{
    std::ofstream out;
    std::string file = fileName.string();

    out.open(file);

    if (!out.is_open())
    {
        std::cout << "Error opening file\n";
    }

    out << std::fixed << std::setprecision(3) << accuracy << "\n";
    for (size_t i = 0; i < tweets.size(); i++)
    {
        if ((tweets.at(i).getID() == truths.at(i).getID()) && tweets.at(i).getSentiment() != truths.at(i).getSentiment())
        {
            out << tweets.at(i).getSentiment() << ", " << truths.at(i).getSentiment() << ", " << tweets.at(i).getID() << "\n";
        }
    }
    out.close();
}