#include <stdio.h>
#include <string.h>
#include <stdlib.h>   
#include <time.h>     

int choice; 
typedef struct {
    int id;
    char text[200];
    char options[4][100];
    char correct;
    int difficulty;
    char Topic[100];
} Question;

void menu();
void decoration1();
void decoration2();
void AddQues(); 
void DeleQues();
void SearchQues();
void ViewAll();
void TakeQuiz();
int isIDExists(int);
void showUsedIDs();

int main() {
    menu();
    return 0;
}
void decoration1() {
    for(int i=0;i<70;i++) {
        printf("=");
    }
    printf("\n");
}
void decoration2() {
    for(int i=0;i<70;i++) {
        printf("-");
    }
    printf("\n");
}

void menu() {
    decoration1();
    printf("\t\t \033[43;30mQUIZ MANAGEMENT SYSTEM \t\t\033[0m\n");// gives yellow color to background of quiz management system
    decoration1();
    printf("1. Add Question\n");
    printf("2. Delete Question\n");
    printf("3. Search Question\n");
    printf("4. View All Question\n");
    printf("5. Take Quizz\n");
    printf("6. Save & Exit\n");
    printf("Enter your choice: ");
    scanf("%d",&choice);

    switch (choice)
    {
    case 1:
        AddQues();
        break;
    case 2:
        DeleQues();
        break;
    case 3: 
        SearchQues();
        break;
    case 4:
        ViewAll();
        break;
    case 5:
        TakeQuiz();
        break;
    case 6:
        printf("Exiting...");
        return; 
    default:
        printf("Invalid choice. Retry!\n");
        menu();
    }
}

void showUsedIDs() {
    FILE *que = fopen("ques.txt", "r");
    if (que == NULL) {
        printf("No questions added yet.\n");
        return;
    }
    /*712 bytes is the memory required for one Question structure, not for reading a single line from the file. char line[256] is only a temporary buffer to read one text line, whose length is much smaller.*/
    char line[256];//stores one line of text from file ie. "ID: 12\n"
    int id;
    printf("Used Question IDs: ");

    while (fgets(line, sizeof(line), que)) {    /* reads (upto 255 characters + \0) line by line and putting every character at a time into the buffer. stops as soon as null is reached. Loop runs per line in the file*/
        if (sscanf(line, "ID: %d", &id) == 1) { /* Tries to match the current line against the format "Id: (number)". If number is succesfully read one integer than it is:1. if not matched returns 0.*/
            //If this line starts with ID: and contains a valid number
            printf("%d ", id);//prints extracted Id
        }
    }
    printf("\n");
    fclose(que);
}

void AddQues() {

    decoration2();
    printf("\t\t       \033[43;30mADD NEW QUESTION \t\t\033[0m\n");
    decoration2();
    FILE *que;
    que=fopen("ques.txt","a");
    
    if(que==NULL) {
        printf("Error opening File!\n");
        return;
    }

    int id;
    showUsedIDs();//prints all the used ids to help identify the unused.

    //checks whether the id is not repeated again
    do {
       printf("Enter a UNIQUE Question ID: ");
       scanf("%d", &id);

       if (isIDExists(id)) {
         printf("ID %d already exists! Please choose another.\n", id);
        }
    } while (isIDExists(id));

    getchar();//clears the buffer

    char text[200];
    printf("Enter Question: ");
    fgets(text, sizeof(text), stdin);//stores 1st line(question) of input from stdin. This line is stored in text array.

    //fgets reads and stores option line.
    char option[4][100];
    printf("Enter Option A: ");
    fgets(option[0], sizeof(option[0]), stdin);

    printf("Enter Option B: ");
    fgets(option[1], sizeof(option[1]), stdin);

    printf("Enter Option C: ");
    fgets(option[2], sizeof(option[2]), stdin);

    printf("Enter Option D: ");
    fgets(option[3], sizeof(option[3]), stdin);

    char correct;
    printf("Enter Correct Option (A/B/C/D): ");
    scanf(" %c", &correct);

    int difficulty;
    printf("Enter Difficulty (1-Easy, 2-Medium, 3-Hard): ");
    scanf("%d", &difficulty);

    char topic[100];
    getchar();   // clear newline
    printf("Enter Topic (from: output based, theory, pointer, Function,Loop, Dynamic, Arrays): ");
    fgets(topic, sizeof(topic), stdin);


    fprintf(que, "ID: %d\n", id);
    fprintf(que, "Question: %s", text);
    fprintf(que, "A: %s", option[0]);
    fprintf(que, "B: %s", option[1]);
    fprintf(que, "C: %s", option[2]);
    fprintf(que, "D: %s", option[3]);
    fprintf(que, "Correct: %c\n", correct);
    fprintf(que, "Difficulty: %d\n", difficulty);
    fprintf(que, "Topic: %s\n\n", topic);


    fclose(que);

    printf("Question Added Successfully!\n");
    printf("Returning To Main Menu...\n");
    menu();
}

void DeleQues() {
    decoration2();
    printf("\t\t\t    \033[43;30mDELETE QUESTION\t\t\033[0m\n");
    decoration2();

    int id;
    printf("Enter Question ID to Delete: ");
    scanf("%d",&id);

    FILE *src = fopen("ques.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (src == NULL || temp == NULL) {
        printf("Error opening file!\n");
        if (src) {
            fclose(src);}
        if (temp){
             fclose(temp);}
        return;
    }

    char line[300];
    int skip = 0; // flag to skip lines of the question to delete

    while (fgets(line, sizeof(line), src)) {
        // Check if this line starts with "ID: <id>"
        int file_id;

        //sscanf returns the number of successfully matched and assigned items. If ID is matched, it returns 1. If ==1, Start skipping that Id question.
        if (sscanf(line, "ID: %d", &file_id) == 1 && file_id == id) {
            skip = 1; // start skipping this question
            continue;
        }

        //If we are in skip mode AND the current line is empty, stop skipping.
        if (skip && line[0] == '\n') {
            skip = 0;
            continue;
        }

        if (!skip) {// copying the src file to temp file
            fputs(line, temp);
        }
    }

    fclose(src);
    fclose(temp);

    // Replacing the src file to ques.txt file
    remove("ques.txt");
    rename("temp.txt", "ques.txt");

    printf("Question with ID %d deleted successfully!\n", id);
    printf("Returning To Main Menu...\n");
    menu();
}

void SearchQues() {
    decoration2();
    printf("\t\t     \033[43;30mSEARCH QUESTION \t\t\033[0m\n");
    decoration2();

    FILE *que;
    que = fopen("ques.txt", "r");
    if (que == NULL) {
        printf("Error opening File!\n");
        return;
    }

    int targetID;
    printf("Enter Question ID to search: ");
    scanf("%d", &targetID);

    char line[256];
    int found = 0;

    while (fgets(line, sizeof(line), que)) {
        //strncmp compares characters upto n=3 that is 'ID:' line of two strings. Hence marking the new question beginning
        if (strncmp(line, "ID:", 3) == 0) {
            int id;
            sscanf(line, "ID: %d", &id);
            if (id == targetID) {
                //now it compares the target id with id given in the file
                found = 1;
                printf("%s", line); 
                printf("Question found!! \n");

                //prints the after lines of that question id
                while (fgets(line, sizeof(line), que) && strcmp(line, "\n") != 0) {
                    printf("%s", line);
                }
                break;
            }
        }
    }

    if (!found) {
        printf("Question with ID %d not found!\n", targetID);
    }

    fclose(que);
    printf("\nReturning To Main Menu...\n");
    menu();
}

void ViewAll() {
    decoration2();
    printf("\t\t     \033[43;30mVIEW ALL QUESTION \t\t\033[0m\n");
    decoration2();
    FILE *que;
    que=fopen("ques.txt","r");
    
    if(que==NULL) {
        printf("Error opening File!\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), que)) {
         printf("%s", line);
    }

    fclose(que);
    printf("Returning To Main Menu...\n");
    menu();
}

int isIDExists(int id) {
    FILE *que = fopen("ques.txt", "r");
    if (que == NULL) return 0;

    char line[256];
    int file_id;

    while (fgets(line, sizeof(line), que)) {
        if (sscanf(line, "ID: %d", &file_id) == 1) {
            if (file_id == id) {
                fclose(que);
                return 1;   // ID already exists
            }
        }
    }
    fclose(que);
    return 0;   // ID is unique
}

void TakeQuiz() {
    decoration2();
    printf("\t\t     \033[43;30mQUIZ TIME \t\t\033[0m\n");
    decoration2();

    srand(time(NULL));

    FILE *que = fopen("ques.txt", "r");
    if (que == NULL) {
        printf("Error opening file!\n");
        return;
    }

    Question questions[100];
    Question filtered[100];
    int count = 0, fcount = 0;
    char line[256];

    /* ---------- READ ALL QUESTIONS ---------- */
    while (fgets(line, sizeof(line), que)) {
        if (strncmp(line, "ID:", 3) == 0) {

            sscanf(line, "ID: %d", &questions[count].id);

            fgets(questions[count].text, sizeof(questions[count].text), que);
            fgets(questions[count].options[0], sizeof(questions[count].options[0]), que);
            fgets(questions[count].options[1], sizeof(questions[count].options[1]), que);
            fgets(questions[count].options[2], sizeof(questions[count].options[2]), que);
            fgets(questions[count].options[3], sizeof(questions[count].options[3]), que);

            fgets(line, sizeof(line), que); // Correct
            sscanf(line, "Correct: %c", &questions[count].correct);

            fgets(line, sizeof(line), que); // Difficulty
            sscanf(line, "Difficulty: %d", &questions[count].difficulty);

            fgets(line, sizeof(line), que); // Topic
            sscanf(line, "Topic: %[^\n]", questions[count].Topic);

            fgets(line, sizeof(line), que); // blank line
            count++;
        }
    }
    fclose(que);

    if (count == 0) {
        printf("No questions available!\n");
        return;
    }

    // ASK FOR TOPIC
    char chosenTopic[100];
    getchar();  // clear buffer
    printf("Enter Topic (output based, theory, pointer, Function,Loop, Dynamic, Arrays): ");
    fgets(chosenTopic, sizeof(chosenTopic), stdin);
    //reads input line from file

    //----chosenTopic[strcspn(chosenTopic, "\n")] = 0;
    //strcspn: String Complement span. It finds the position of the '\n' character. 
    //in short: strcspn(...\n) finds where the newline is and it assigns 0 which replaces with a null so the string ends cleanly
    for (int i = 0; chosenTopic[i] != '\0'; i++) {
    if (chosenTopic[i] == '\n') {
        chosenTopic[i] = '\0';
        break;
    }
}

    //FILTER QUESTIONS BY TOPIC 
    for (int i = 0; i < count; i++) {
        if (strcasecmp(questions[i].Topic, chosenTopic) == 0) {
            filtered[fcount++] = questions[i];
        }
    }

    if (fcount == 0) {
        printf("No questions found for topic: %s\n", chosenTopic);
        return;
    }

    /* ---------- SHUFFLE FILTERED QUESTIONS ---------- */
    for (int i = fcount - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Question temp = filtered[i];
        filtered[i] = filtered[j];
        filtered[j] = temp;
    }

    /* ---------- NUMBER OF QUESTIONS ---------- */
    int numQ;
    printf("Enter number of questions to attempt (Max %d): ", fcount);
    scanf("%d", &numQ);

    if (numQ <= 0 || numQ > fcount) {
        printf("Invalid number of questions!\n");
        return;
    }

    /* ---------- QUIZ START ---------- */
    int score = 0;
    char ans;

    for (int i = 0; i < numQ; i++) {
        decoration2();
        printf("Q%d. %s", i + 1, filtered[i].text);
        printf("%s", filtered[i].options[0]);
        printf("%s", filtered[i].options[1]);
        printf("%s", filtered[i].options[2]);
        printf("%s", filtered[i].options[3]);

        printf("Your Answer (A/B/C/D): ");
        scanf(" %c", &ans);

        char correct = filtered[i].correct;

        if (ans >= 'a' && ans <= 'z') ans -= 32;
        if (correct >= 'a' && correct <= 'z') correct -= 32;

        if (ans == correct) {
            printf("Correct Answer!\n");
            score++;
        } else {
            printf("Wrong Answer!\n");
            printf("Correct Answer: %c\n", correct);
        }
    }

    /* ---------- RESULT ---------- */
    decoration1();
    printf("\nQuiz Completed!\n");
    printf("Topic: %s\n", chosenTopic);
    printf("Your Score: %d / %d\n", score, numQ);

    if (score == numQ)
        printf("Excellent! Perfect score!\n");
    else if (score >= numQ / 2)
        printf("Good job! Keep improving!\n");
    else
        printf("Practice more! You’ll get better!\n");

    decoration1();

    printf("Returning to Main Menu...\n");
    menu();
}
