The results folders are from our run.

Here are the steps to run them:

Step 1 : Filtering non symmetric of A_n(Pi) up to 12
 - Go to Filtering non-symmetry/n_4.cpp, this is the n = 4 symmetry. it will output in4.inp
 - Go to n_up_to_12.cpp and change n variable to 5 and the 2 freopen lines. it should input in4.inp and output in5.inp
 - repeat for n up to 12 (it can take a whole day of computing at n = 12). By the end you should have in12.inp
 
Step 2 : Computation 4.14
 - set n = 4 in 4.14.cpp, it should input in12.inp and output lm4.inp (change the freopen lines) 
 - set n from 5 to 9 (10 if you wish) and change the input/output files. By the end you should have lm9.inp (or more)

Step 3 : Reverse - Complement grouping
 - rc.cpp should input lm9.inp and output rc.txt

Step 4 : Grouping by A_n(Pi) at n = 9
 - grouping.cpp should input rc.txt and output gr_checked_sym.txt It is for raw data type of each group and sets, the format is 
 [number of groups]
 [size of group 1]
 [1st element in group 1]
 [...]
 [last element in group 1]
 [size of group 2]
 [...]

 - grouping_form.cpp do the same thing, but it also decode the permutation data, and give a representative of each group.

Step 5 : print out the symmetrically avoided sets
 - This is done by taking the exclusion of in12.inp and lm9.inp 
 - to_set.cpp (input the concatenated file) should decode them and print


Note : 
The implementations have clear explanations.
The permutations are encoded by lexicography order. 
The sets in S4 are encoded by bitmask of permutations size 4 (which are also encoded by lexicography order).

 