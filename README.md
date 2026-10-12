# M2OEP-crmcwill

## Summary
 This project is a life insurance policy manager. It allows the user to keep track of 3 different kinds of
 life insurance policies: term life, whole life, and annuities. I was quite bold when I set out to complete 
 this project and unfortunately I was not able to finish the project.
 
In terms of concepts used in the project I used inheritance extensively. The big overall class is Portfolio which has
a list of policies as well as a mortality table which is another class I created. Policy is a parent class that
TermLife, Annuity, and WholeLife all inherit from. 
For file input and output I read the mortality table from a CSV. There is also functionality to read in a portfolio from a file and write
a report to a file. 

## Known Bugs
The describe function does not work for the WholeLife class.
There are probably a lot more bugs that I just don't have time to find :).
With more time I would have fully debugged the program and added the testing suite for this project.

## Self-grading
I believe I should earn 150 for this project. I have 3 unique classes that inherit from Policy. Portfolio has a list of policies
as well as a Mortality table, each earning 20 points. Each Policy also has a Policyholder. Policy also has its own mortality table object.
With file I/O I use it to read in my mortality table, and it is used to read in portfolio information and export portfolio information.
I'm deducting points for the lack of comments and video as I did not have the time to add those aspects.
While my project is unfinished I believe my classes are well implemented and are a good example of the application 
of inheritance.

