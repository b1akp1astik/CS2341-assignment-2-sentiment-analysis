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

DSString Tweet::getWordAt(size_t index) const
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
    text.toLower();
    words.push_back(text.tokenize(" "));
    while (words.at(words.size() - 1) != "\0")
    {
        words.push_back(text.tokenize(" "));
    }
    words.pop_back();
}
