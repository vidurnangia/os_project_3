12/08 8:51 PM

Project 3: in this project I will utilize a b-tree to facilitate a program that manages index files. Users of the programs will be able to create insert and search files.

Session 1: 12/08/2026 9:00 PM

For my first session, I want to establish the skeleton of the code. I need to refresh my memory on the b-tree and its workings. So far I think I will use to start a btree class with insert, search, traverse functions. from there i will continue. I will also set up some structures and the introductory code.

I have just concluded my 1st session. I was able to write the struct code block that will be used for the tree functions and structure. I have a better understanding of how the project will continue. I need to ensure I do error handling at the beginning and make sure my data types are correct. But so far so good, will continue back in a little.

Session 2: 12/09/2026 6:17 PM

Alright in this session I am hoiping to tackle the b-tree and at least an insert or delete function. My plan is to test the struct's usability by implementing one tree function. By implementing one tree function i can test my tree structure. I feel confident in this project, reflecting my growth as a programmer, student, and overall professional. I can't wait to accomplish much in this session!

As I was coding my laptop was unable to keep up with some tests and the codespace has frozen. SInce my last laptop was stolen from me, this rudimentary one does not work as well. Anyway, I was able to get an understanding of the tree. I continuously saw that error handling needs to be written now as a necessary case for creating. I will do that next and uncomment the places that I have left for error handling. I will continue tomorrow hoping the code has saved and the machine is restored. Oh, I also understood needing to keep the opened file limited to read only or binary so that has been written. Will continue tomorrow.

Session 3: 12/10/2026 10:43 AM

Im feeling better about this session since I am clear about my next steps. My last few sessions informed me that I need to make an error handler I can throw and manipulate. That will probably go at the top of my code. I will also finish the b-tree to later be able to continue and use the tree. These are the goals I have set out for session 3. How I am feeling is confident, careful, and determined. 

Mid-session update: As I continue to code, I am realizing that my private inits for the btree are insufficient. I need a write function and a write function that maintains sync between root and the next block. I need a node read and write as well. And later to be able to manipulate i will need a split of node of u64. I will write these in the coming hours of this session.

I have just concluded my 3rd coding session. In this session I was able to implement error handling. Additionally, I debugged some errors I had had where I was putting only variable initiations in the private class definition of the BTree class. I did some reorganization and rewrote the read and write private functions for the nodes and blocks. I am goood to continue a little later. In the next session I plan to finish writing the code and focus my last day on debugging.

Session 4: 12/10/2026 2:18 PM

In this session, which may be quite long, I hope to finish coding the rest of the project. This is a lofty goal but I am sure it will be ok especially since the bulk is done. The hard part will be debugging and putting it all together at the end. I hope this will be a good session!

I have completed the session. Although it doesnt look like much coding, I spent this session working with the textbook. I was honestly confused to continue the readcsv function but I researched the string functions I needed to do. So ya, I have a better understanding and am excited to start the next section tomorrow which I will do the readcsv function and finish the code! Yay!

Session 5: 12/11/2026 8:47 PM

So in the last session I kind of figured out mentally how to do a readcsv function through research and looking through class stuff. In this session I will write the readcsv function and hopefully my 2 runners as well to acheieve the code specs. After this, either in this or the next session depending on how long I sit for, I hope to also debug the existing code and get it to run. Currently my code appears error free but it must all work together, right? Alright going to have a good session.

*committed this as the wrong thing. editing for a recommit

Mid final session: I have just about finished the code. I still have a few more hours left before I have to submit so I will just continue on this session. I will debug and complete the code in this session.

Finished! My goodness debugging took so long. I had several errors I had to fix. I had locals being created that would dissapear after the constructor closed making them unusable. I had the insert allocating twice for every 1st key. The split function I had was backwards and assigned roles in reverse. And I dont think my split was even called in my insert. I was able to fix these, clean up my code, use more industry standardized variable names and logic. Then tested.

Additionally, it is a challenge for me to test code without direct output. But the files were right and I echo tested everything so it should be good.

All done!
