#include "Tweet.h"

// instructors and functions implemented

Tweet::Tweet()
    : tweetData{""}, sentiment{""}, id{""}, date{""}, query{""}, user{""}, theTweet{""}
{
}

Tweet::Tweet(DSString aTweet)
{
    tweetData = aTweet;
    if (tweetData.length() > 13)
    {
        sentiment = aTweet.tokenize(",");
        id = aTweet.tokenize("\0");
    }
    tokenizeTweet(tweetData);
}

bool Tweet::operator==(const Tweet &rhs) const
{
    if (id == rhs.id)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool Tweet::operator!=(const Tweet &rhs) const
{
    if (id != rhs.id)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool Tweet::operator<(const Tweet &rhs) const
{
    if (id < rhs.id)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Tweet::setTweetData(DSString aTweet)
{
    tweetData = aTweet;
}

void Tweet::setSentiment(DSString theSentiment)
{
    sentiment = theSentiment;
}

DSString Tweet::getSentiment() const
{
    return sentiment;
}

bool Tweet::isGood() const
{
    if (getSentiment() == "4")
    {
        return true;
    }
    else
    {
        return false;
    }
}

DSString Tweet::getID() const
{
    return id;
}
DSString Tweet::getTheTweet() const
{
    return theTweet;
}

DSString Tweet::getWordAt(size_t index)
{
    return words.at(index);
}
size_t Tweet::getWordCount() const
{
    return words.size();
}

// needs changes to work with updated tokenize function
void Tweet::tokenizeTweet(DSString aTweet)
{

    sentiment = aTweet.tokenize(",");

    if ((sentiment != "4") && (sentiment != "0"))
    {
        id = sentiment;
        sentiment = "";
    }
    else
    {
        id = aTweet.tokenize(",");
    }
    date = aTweet.tokenize(",");

    query = aTweet.tokenize(",");

    user = aTweet.tokenize(",");

    theTweet = aTweet.tokenize("\0");
}

void Tweet::tokenizeWords()
{

    DSString text = theTweet;
    text = text.toLower();
    size_t start;
    size_t stop;

    for (size_t i = 0; i < text.length(); i++)
    {
        if (text[i] > 96 && text[i] < 123)
        {
            start = i;
            stop = 0;
            while (text[i] > 96 && text[i] < 123)
            {
                i++;
                stop++;
            }
            if (text[i] == 39)
            {
                DSString temp = text.substring(start, stop);
                i++;
                while (text[i] > 96 && text[i] < 123)
                {
                    i++;
                    stop++;
                }
                words.push_back(temp + text.substring(start, stop));
            }
            else
            {
                words.push_back(text.substring(start, stop));
            }
        }
    }
}
