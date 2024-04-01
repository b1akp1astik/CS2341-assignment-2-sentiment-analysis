# Assignment 2: Answers

**Complete this document, commit your changes to Github and submit the repository URL to Canvas.** Keep your answers short and precise.

Your Name: Harley Gribble

Used free extension: [ ] 24 hrs or [ ] 48 hrs

[X] Early submission (48 hrs)

[X] Bonus work. Describe: accuracy percentage of 72.4%

Place [x] for what applies.


## UML Diagram

Add your UML class diagram here.

Replace the following image with your diagram. You can draw it by hand and take a photo.
![UML Class Diagram](UML_class.png)

## Answers

1. How do you train the model and how do you classify a new tweet? Give a short description of the main steps.

    > For my taining program I go through the list of tweets and parse it into the comma seperated categories from the csv file. I then tokenize the tweets actual text, set it to lower case, remove any special characters, and stem with porter2. I then create a vector of each induvidual word that appears throughout the tweets and count how many good and bad tweets they appear in. I count the word as good or bad based on which appearance was greater. To classify the new tweets I break them up in the same method and compare their words to my vector of sentiment rated words. I assign the tweets sentiment based on wether it has more good or bad words.

2. How long did your code take for training and what is the time complexity of your training implementation (Big-Oh notation)? Remember that training includes reading the tweets, breaking it into words, counting, ... Explain why you get this complexity (e.g., what does `N` stand for and how do your data structures/algorithms affect the complexity).

   > Training took 5.7 seconds. My time complexity is O(tk+t(k+mk+kc)+tmw+wlogw+sw+w) = O(tk+tk+tkm+tkc+wtm+wlogw+ws+w) = O(tk(2+m+c)+w(tm+logw+s+1)) = O(tk(m+c)+w(tm+logw+s)), where t is tweets, k is characters in string, w is words vector elements, s is stop words, c is categories within a tweet, and m is tweets words vector elements. This is mostly due to how the tokenizing of my tweets operates in create tweets and how my DSString tokenizer relies on find O(n*m) and substring O(n). It could certainly be improved upon.

3. How long did your code take for classification and what is the time complexity of your classification implementation (Big-Oh notation)? Explain why.

   > Predict took 18.5 seconds. My time complexity is O(tk+t(k+mk+kc)+tmw) = O(2tk+tkm+tkc+tmw) = O(t(k+km+kc+mw)) = O(t(k(m+c)+mw)), where t is tweets, k is characters in string, w is words vector elements, c is categories within a tweet, and m is tweets words vector elements. My time complexity is nearly identical to train because it uses the same code, but instead of filling the vector of words it compares with the new tweet objects and doesnt require the additional word vector manipulation since the vector is the same. Clearly with a full vector to search through on each loop it takes much longer, 3 times as long roughly.

4. What accuracy did your algorithm achieve on the provides training and test data? 

   > My accuracy: 72.4%

   The TA will run your code on Linux and that accuracy value will be used to determine your grade.

5. What were the changes that you made that improved the accuracy the most?
   
   > The biggest improvement was actually setting the default sentiment to good if I cant determine the tweets sentiment based on the words. it improved my accuracy about 3%. I also got a slight improvement from improving my tokenizing, and running a stemmer. Any other changes i've made have only made things worse. I even attempted to give the words varying weights for good or bad and that tanked my accuracy to 50%.

6. How do you know that you use proper memory management? I.e., how do you know that you do not have
   a memory leak?

   > I ran my code through Valgrind and it shows no leaks or memory issues both with the DSString test program and the actual sentiment classifier program. I also provided every new operator with a corresponding delete.

6. What was the most challenging part of the assignment?

   > I struggled mostly with getting my accuracy up. I initially struggled figuring out how to make the DSString class without using Strings. Once I had that operational the actual classification was not terrible, however, improving it even a small percentage was very challenging.