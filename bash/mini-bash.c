#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h> 
#include<sys/types.h>
#include<sys/wait.h>
#include<fcntl.h>
// #include<readline/readline.h>
// #include<readline/history.h>

#define MAX_ARGS 1000 // defining the the max_args as a macro with value 1000
#define MAX_SIZE 1024 // defining the max_size as a macro with value 1024


typedef struct SpecialCharParsing { // The special character struct basically has all the special characters
    char *inputRedirect; // This one is for input redirection
    char *outputRedirect; // output redirection
    char *appendRedirect; // this one is for the redirection of output (>>) and appending it to a file
    char **plusArgs[2];  // this one is used for the + special character
    int error; // I have initialized an error flag here
} SpecialCharParsing;

void preprocessingOfInput(char *input, char *output) { // The preprocessing of the input function is the function that preprocesses the input on the basis of spaces 
    int i = 0, j = 0; // initializing the integers i = 0 and j = 0;

    // The loop iterates over each char in the input string
    while(input[i] != '\0' && j < MAX_SIZE-2) { // here it leaves the spaces and ensures that the output does not overflows
        if(input[i] == '>') { // this one detects the >> in the input arguments by the user, it also adds spaces between the before and after the ">>" symbol
            if(input[i+1] == '>') {
                output[j++] = ' ';
                output[j++] = '>';
                output[j++] = '>';
                output[j++] = ' ';
                i = i + 2;
            } else { // this condition checks for the > in the input arguments by the user, it also adds spaces between the before and after the ">" symbol
                output[j++] = ' ';
                output[j++] = '>';
                output[j++] = ' ';
                i++;
            }
        } else if(input[i] == '<' || input[i] == '+') { // this condition puts the space around the < and + char
            output[j++] = ' ';
            output[j++] = input[i++];
            output[j++] = ' ';
        } else {
            output[j++] = input[i++]; // this condition works for the normal characters
        }
    }

    output[j] = '\0';  // this one ensures that the output string is null-terminated
}

// The splitting function takes in 4 arguments like input array, *args[], max args and delim
void splitting(char *input, char *args[], int max_args, int split_type, const char *delim) {
    int i = 0;

    char *token = strtok(input, delim); // this one tokenizes the string and stores the tokenized first string item into *token arr

    while(token != NULL && i < max_args - 1) { // this one iterates through the token and checks if it is not equal to NULL, also checks for maximum args and continues to extract the tokens until that condition 
        while(*token == ' ') token++; //  moves the token forward until the first non space char is found

        char *end = token + strlen(token) - 1;
        while(end > token && *end == ' ') { // finds the last char in the token
            *end = '\0'; // works backwards to trim the trailing spaces by replacing them with '\0'
            end--;
        }

        args[i++] = token; // stores the cleaned up token in args
        token = strtok(NULL, delim); // fetches the next token from the input string using the same delimiter
    }

    args[i] = NULL; // this ensures that the token list is terminated with NULL
}

void splittingBySpace(char *input, char *args[], int max_args) { // The splitting by space takes three arguments like input[], args[][], and max args
    int i = 0;

    char *token = strtok(input, " "); // this one tokenizes the input string from the user stores the first token

    while(token != NULL && i<max_args - 1) { // runs on the condition to extract the token
        args[i++] = token; // stores the token in the args
        token = strtok(NULL, " "); // fetches the next token from the input string
    }

    args[i] = NULL; // ensures that the token terminates with a NULL character
}

int findingSpecialChars(char *args[], const char *token) { // The finding special character basically takes in two arguments args and tokens
    for(int i = 0; args[i] != NULL; i++) { // iterates over the args until it reaches NULL
        if(strcmp(args[i], token) == 0) { // compares the argument and the tokens and on success returns the pos the spcial char is at
            return i; 
        }
    }
    return -1;
}

// handle special char function handles the special chars this takes in two arguments args and the struct special char parsing 
int handleSpecialChars(char *args[], SpecialCharParsing *res) {

    // here we basically set all the object from the struct to NULL
    res->inputRedirect = NULL; 
    res->outputRedirect = NULL;
    res->appendRedirect = NULL;
    res->plusArgs[0] = NULL;
    res->plusArgs[1] = NULL;
    res->error = 0;

    int idx;

    // input redirection
    // this one finds the < saves the file after it
    idx = findingSpecialChars(args, "<"); // finds the special char "<"
    if(idx != -1) { // if the idx is not equal to -1 enters the condition
        if(args[idx + 1]) { 
            res->inputRedirect = args[idx+1]; // saves the filename
            for(int j = idx; args[j+2] != NULL; j++) {
                args[j] = args[j+2]; // shifts left to remove operator and file
            }
            args[idx] = NULL; // clear the trailing
        } else { // handles the error if no file is provided
            fprintf(stderr, "No file after '<'\n");
            res->error = 1;
            return;
        }
    }

    idx = findingSpecialChars(args, "+");

    // plus char handling
    // validates the pos of "+" 
    // cpatures the value before and after the +
    // stores them in the plusArgs
    if(idx!=-1) {
        if(idx == 0 || args[idx+1] == NULL) { 
            fprintf(stderr, "Invalid '+' usage\n");
            res->error = 1;
            return 1;
        }

        static char *plusFile[3];

        plusFile[0] = args[idx-1]; // takes in the files from the arguments
        plusFile[1] = args[idx+1];
        plusFile[2] = NULL;

        res->plusArgs[0] = plusFile; // saves the file

        int i = idx - 1;

        while(args[i+1] != NULL) {
            args[i] = args[i+2]; // shifts left to remove the operator and filename
            i++;
        }

        args[i] = NULL;
        args[i+1] = NULL;
    }

    // output redirection
    // similar to input redirection 
    idx = findingSpecialChars(args, ">");
    if(idx != -1) {
        if(args[idx + 1]) {
            res->outputRedirect = args[idx+1]; // stores the ouput file
            for(int j = idx; args[j+2] != NULL; j++) {
                args[j] = args[j+2]; // shifts left to remove the operator and file
            }
            args[idx] = NULL;
        } else { // handles the error if file is not provided
            fprintf(stderr, "No file after '>'\n");
            res->error = 1;
            return;
        }
    }

    // append the output of the file to redirection
    // similar to the output redirection
    idx = findingSpecialChars(args, ">>");

    if(idx != -1) {
        if(args[idx+1]) {
            res->appendRedirect = args[idx+1]; // stores the file
            for(int j = idx; args[j+2] != NULL; j++) {
                args[j] = args[j+2]; // shifts left to remove the operator and the file
            }
            args[idx] = NULL;
        } else { // handles error if the file is not provided
            fprintf(stderr, "No file after '>>'\n");
            res->error = 1;
            return 1;
        }
    }

    return 0;

}

void changeDir(char * command[]) { // The change directory function takes in the argument command[][]
    
    if(command[1] == NULL) { // if nothing is provided after the cd command then it redirects it to the home directory
        char * home = getenv("HOME"); // goes to the home directory

        if(home != NULL) { // if it does not gets the home dir then throws error
            if(chdir(home) != 0) {
                perror("cd failed");
            }
        }
    } else {
        if(chdir(command[1]) != 0) { // else goes to the directory provided in the args 1 and if the directory not present throws error
            perror("cd failed");
        }
    }
}


void systemCommands(char *command[]) { // This is used to run the system commands of the linux

    int p1 = fork(); // forks the child from the main

    if(p1 == -1) { // error if the fork function fails and returns -1
        perror("Failed to fork the process");
        exit(EXIT_FAILURE);
    }

    if(p1 == 0) {

        // if(bgProcess) {
        //     setsid();
        // }
        // changes the child into the command written by the user using exec family
        if(execvp(command[0], command) < 0) {
            printf("\n Command cannot be executed\n");
        }
        exit(0);
    } else {
        wait(NULL); // parent waits till the chils gets executed
        return;
    }

}

void trim_trailing_whitespace(char *str) { // this function is used to trim all the white spaces newlines or anything related to spaces provided by the user
    int len = strlen(str);
    while (len > 0 && (str[len-1] == '\n' || str[len-1] == ' ' || str[len-1] == '\r')) {
        str[len-1] = '\0';
        len--;
    }
}

void inputRedirection(char * command[], char *inputFile) { // Input redirection

    int process = fork(); // forks the child from the main

    if(process == -1) { // throws error if not able to execute the fork
        perror("Failed to fork the process");
        exit(EXIT_FAILURE);
    }

    if(process == 0) {

        int fd = open(inputFile, O_RDONLY); // opens the file in RDONLY mode

        if(fd < 0) {
            perror("Failed to open file");
            exit(1);
        }

        dup2(fd, 0); // input redirection, redirects the input to the fd opened

        close(fd);

        execvp(command[0], command); // used to change the forked child to the specific commands
        perror("evecvp");
        exit(1);

    } else {
        waitpid(process, NULL, 0); // parent waits for the child to executes
    }

}

void outputRedirection(char * command[], char *outputFile) { // output redirection

    int process = fork(); // forks the child from the main process

    if(process == -1) { // if the fork fails
        perror("Failed to fork the process");
        exit(EXIT_FAILURE);
    }

    if(process == 0) {

        int fd = open(outputFile, O_CREAT | O_RDWR, 0644); // open the file in read write mode and if the file does not exists then creates it

        if(fd < 0) { // if the fd is less than 0
            perror("Failed to open the file\n");
            exit(1);
        }

        dup2(fd, 1); // output redirection, redirects the output of the command in to the file
        
        close(fd);

        execvp(command[0], command); // changes the process to designated command by the user
        perror("execvp");
        exit(1);
    

    } else {
        waitpid(process, NULL, 0); // parent waits 
    }

}

// similar to output redirection just opens the file in read write and append mode
void outputAppendRedirection(char *command[], char *outputFile) {

    int process = fork();

    if(process == -1) { // if the fork fails
        perror("Failed to fork the process");
        exit(EXIT_FAILURE);
    }

    if(process == 0) {

        int fd = open(outputFile, O_CREAT | O_RDWR | O_APPEND, 0644);

        if(fd < 0) {
            perror("Failed to open the file\n");
            exit(1);
        }

        dup2(fd, 1);

        close(fd);

        execvp(command[0], command); // changes the command to designated user input
        perror("execvp");
        exit(1);

    } else {
        waitpid(process, NULL, 0); // waits for the child
    }

}

// void sequentialExecution(char *command[]) {

//     int process = fork();

//     if(process == -1) {
//         perror("Failed to fork the process");
//         exit(EXIT_FAILURE);
//     }

//     if(process == 0) {
//         for(int i = 0; i<5; i++) {
//             if(execvp(command[0], command) < 0) {
//                 printf("Command cannot be executed\n");
//                 break;
//             }
//         }
//         exit(0);
//     } else {
//         waitpid(process, NULL, 0);
//     }

    

// }

void pipeHandling(char *input, int reverse) { // handles the piping operation
    char *command[MAX_ARGS];
    int numCommands = 0;
    char processed[MAX_SIZE];

    preprocessingOfInput(input, processed); // the input is preprocessed and any spaces are added or removed
    splitting(processed, command, MAX_ARGS, 0, "|"); // split on the basis of | special character

    // count the commands
    while(command[numCommands] != NULL) numCommands++;

    if(reverse) { // this one is used for the reverse piping operation where the input is checked form right to left
        int left = 0, right = numCommands - 1;
        while(left < right) {
            char *temp = command[left];
            command[left] = command[right];
            command[right] = temp;
            left++;
            right--;
        }
    }


    int pipe_fd[2 * (numCommands-1)];  // pipe fd is created

    for(int i = 0; i<numCommands-1; i++) { // iterates over the number of commands
        if(pipe(pipe_fd + i * 2) < 0) { // executes the pipe and if it fails throws error
            perror("pipe");
            exit(EXIT_FAILURE);
        }
    }

    for(int i = 0; i<numCommands; i++) {
        char *args[MAX_ARGS];
        char temp[MAX_SIZE];

        preprocessingOfInput(command[i], temp);
        splittingBySpace(temp, args, MAX_ARGS); // splits on spaces

        int process = fork(); // forks the child from main

        if(process == 0) {
            if(i != 0) {
                if(dup2(pipe_fd[(i-1) * 2], 0) < 0) { // redirects the input of a command using the dup2 system call
                    perror("dup2 input");
                    exit(EXIT_FAILURE);
                }
            }

            if(i != numCommands-1) {
                if(dup2(pipe_fd[i*2+1], 1)< 0) { // redirects the output using the dup2 system call
                    perror("dup2 output");
                    exit(EXIT_FAILURE);
                }
            }

            for(int j = 0; j<2*(numCommands-1); j++) {
                close(pipe_fd[j]); // closes the pipes in the child
            }

            // executionOfCommands(args);
            execvp(args[0], args);
            perror("execvp failed");
            exit(EXIT_FAILURE);
        }
    }

    for(int i = 0; i<2*(numCommands-1); i++) {
        close(pipe_fd[i]); // closes the pipe in the parent
    }

    for(int i = 0; i<numCommands; i++) {
        wait(NULL); // waits for the child
    }
}

void plusSpecialChar(char *command[]) { //executes the plus special operator

    int sourceFile = open(command[0], O_RDONLY); // opens the file in read only mode

    if(sourceFile < 0) { // if fd is less than 0
        perror("Error in opening the source file");
        return 1;
    }

    int destinationFile = open(command[1], O_RDONLY); // opens the destination file in read only mode

    if(destinationFile < 0) { // if fd is less than 0
        perror("Error in opening the destination file");
        return 1;
    }

    char buffer1[MAX_SIZE], buffer2[MAX_SIZE]; // these buffers are used to read from the file and store the contents in them

    int len1 = read(sourceFile, buffer1, MAX_SIZE-1); // reads src file

    int len2 = read(destinationFile, buffer2, MAX_SIZE-1); // reads the destination file

    close(sourceFile); // closes the src file
    close(destinationFile); // likewise the dest file

    if(len1 < 0 || len2 < 0) { // if the lens returned are less than 0 return error
        perror("Error in reading the files");
        return 1;
    }

    buffer1[len1] = '\0';
    buffer2[len2] = '\0';

    trim_trailing_whitespace(buffer1); // removes the trailing spaces
    trim_trailing_whitespace(buffer2);

    char merged1[MAX_SIZE*2]; // two arrays to store the merged contents of the file
    char merged2[MAX_SIZE*2];
    snprintf(merged1, sizeof(merged1), "%s %s", buffer1, buffer2); // first the merged will store buf1 + buf2
    snprintf(merged2, sizeof(merged2), "%s %s\n", buffer2, buffer1); // buf2 + buf1

    sourceFile = open(command[0], O_WRONLY | O_TRUNC); // opens the src file in write only mode and trunc to basically overwrite the contents
    destinationFile = open(command[1], O_WRONLY | O_TRUNC); // similarly for the destination file

    if(sourceFile < 0 || destinationFile < 0) { // returns error
        perror("error in opening the file for writing");

        if(sourceFile >= 0) close(sourceFile); // closes both fds
        if(destinationFile >= 0) close(destinationFile);
        return 1;
    } 

    write(sourceFile, merged1, strlen(merged1)); // writes in the both file the content of the merged arrays
    write(destinationFile, merged2, strlen(merged2));

    close(sourceFile);
    close(destinationFile);

    return 0;
}

void handleDoublePlus(char *input) {// handles the ++ special char
    char *files[MAX_ARGS];
    splitting(input, files, MAX_ARGS, 0, "++");

    for(int i = 0; files[i]!=NULL; i++) {
        char trimmed[MAX_SIZE];
        preprocessingOfInput(files[i], trimmed);
        char *args[MAX_ARGS];
        splittingBySpace(trimmed, args, MAX_ARGS); // preprocessing on the input

        if(args[0] == NULL) continue;

        int fd = open(args[0], O_RDONLY); // opens the files in read only

        if(fd < 0) {
            perror("open");
            continue;
        }

        char buffer[MAX_SIZE];
        int bytesRead;

        while((bytesRead = read(fd, buffer, sizeof(buffer))) > 0) { // writes on the std out using this
            write(1, buffer, bytesRead);
        }

        close(fd);
    }
}

int cntWordsInFile(char *command[]) { // count words function

    for(int i = 0; command[i] != NULL && i < 4; i++) { // iterates over atleast 4 files
        int fd = open(command[i], O_RDONLY); // reads the contents

        if(fd < 0) {
            perror("open");
            continue;
        }


        char buffer[MAX_SIZE]; // buffer to store the read contents

        int bytesRead, wc = 0, checkWord = 0;

        while((bytesRead = read(fd, buffer, MAX_SIZE)) > 0) { // looks for spaces in the file so that appropriate word cnt can be extracted
            for(int j = 0; j<bytesRead; j++) {
                if(buffer[j] == ' ' || buffer[j] == '\n' || buffer[j] == '\t') {
                    checkWord = 0;
                } else if(!checkWord) {
                    checkWord = 1;
                    wc++;
                }
            }
        }

        close(fd);
        printf("%d\n", wc);
    }

    return 0;
    

}


void handleConditionalOperators(char *input, const char *op) { // function to handle the conditional operators

    char *commands[2];
    splitting(input, commands, 3, 0, op); // splits on the basis of the operators

    if(commands[0] == NULL || commands[1] == NULL) return; // if null return

    char processed1[MAX_SIZE], processed2[MAX_SIZE];
    char *args1[MAX_ARGS], *args2[MAX_ARGS];

    preprocessingOfInput(commands[0], processed1); // preprocessing on both the commands from the user
    preprocessingOfInput(commands[1], processed2);

    splittingBySpace(processed1, args1, MAX_ARGS); // splits using space
    splittingBySpace(processed2, args2, MAX_ARGS);

    int process = fork(); // forks the child 

    if(process == 0) {
        execvp(args1[0], args1); // changes to command using exec family
        perror("execvp");
        exit(1);
    } else {
        int status; 
        waitpid(process, &status, 0); // waits for the child to execute
        int executed = (WIFEXITED(status) && WEXITSTATUS(status) == 0); // checks if executed 

        if((strcmp(op, "&&") == 0 && executed) || (strcmp(op, "||") == 0 && !executed)) { // checks for the specific operators
            systemCommands(args2);
        }
    }

}

void executionOfCommands(char *args[]) { // handles the execution of the single commands as well as the one which don't need multiple splits

    SpecialCharParsing parseRes; // parses the special char struct

    // if(handleSpecialChars(args, &parseRes) != 0 || parseRes.error) {
    //     continue;;
    // }

    if(handleSpecialChars(args, &parseRes)) return; 

    if(args[0] == NULL) return;

    if(strcmp(args[0], "cd") == 0) { // executes the cd
        changeDir(args);
    } else if(parseRes.plusArgs[0] != NULL) { // executes the + special char
        plusSpecialChar(parseRes.plusArgs[0]);
    } else if(parseRes.inputRedirect != NULL) { // executes the <
        inputRedirection(args, parseRes.inputRedirect);
    } else if(parseRes.outputRedirect != NULL) { // executes the >
        outputRedirection(args, parseRes.outputRedirect);
    } else if(parseRes.appendRedirect != NULL) { // executes the >>
        outputAppendRedirection(args, parseRes.appendRedirect);
    } else if(args[0][0] == '#') { // executes the # char viz cnt words
        int i = 1;
        while(args[i] != NULL) {
            args[i-1] = args[i];
            i++;
        }

        args[i-1] = NULL;

        cntWordsInFile(args);
    } else {
        systemCommands(args); // executes the basic linux system commands
    }
}

void executeMultipleCommands(char *input, const char *delimiter, int isBackground) { // function to handle the execution of multiple commands

    char *commands[MAX_ARGS];
    char processed[MAX_SIZE];

    preprocessingOfInput(input, processed);
    splitting(processed, commands, MAX_ARGS, 0, delimiter); // splits on the basis of delimiter

    for(int i = 0; commands[i] != NULL; i++) {
        char line[MAX_SIZE];
        preprocessingOfInput(commands[i],line); // preprocessing of the input

        char *args[MAX_ARGS];
        splittingBySpace(line, args, MAX_ARGS);

        if(args[0] == NULL) continue;

        if(isBackground) {
            // backkgroundProcessExec(args); 
            printf("execution pending\n");
        } else {
            executionOfCommands(args); // uses the execution of the single commands afte multi splits
        }
    }

}


void replaceAll(char *str, const char *oldSub, const char *newSub) { // function to handle the replacement of the | and ~

    char buffer[MAX_SIZE];
    char *pos, *temp = str;


    int oldLen = strlen(oldSub);
    int newLen = strlen(newSub);

    buffer[0] = '\0';

    while((pos = strstr(temp, oldSub)) != NULL) { // iterates over to replace the | with ~
        strncat(buffer, temp, pos-temp);
        strcat(buffer, newSub);
        temp = pos + oldLen;
    }

    strcat(buffer, temp);
    strcpy(str, buffer);

}



int main(int argc, char *argv[]) {

    char *input = malloc(MAX_SIZE); // input that is given by the user
    char *args[MAX_ARGS]; // args for the multi commands
    // char *semicolonCommands[MAX_ARGS]; 
    char processed[MAX_SIZE]; // processed to get the processed input

    
    while(1) {
        printf("mbash25$ "); //prints the mbash for the bash
        fflush(stdout);

        int fdRead = read(STDIN_FILENO, input, MAX_SIZE - 1); // reads the input

        if(fdRead <= 0) {
            if(fdRead == -1)  // if fails to read
                perror("failed to read");
            break;
        }

        
        input[fdRead] = '\0';

        if(input[strlen(input) - 1] == '\n') {
            input[strlen(input) - 1] = '\0'; // removes the new lines 
        }
        

        if(strcmp(input, "killterm") == 0) { // used to kill the terminal
            break;
        }

        if(strlen(input) == 0) continue; // if input is not provided continue to see the bash

        int splitType;

        // if(strchr(input, '+')) {
        //     splitType = SPLIT_PLUS;
        // } else if(strchr(input, '<')) {
        //     splitType = SPLIT_LEFT_ARROW;
        // } else {
        //     splitType = SPLIT_SPACE;
        // }

        // if(strchr(input, ';')) {
        //     splitType = SPLIT_SEMICOLON;
        // } else {
        //     splitType = SPLIT_SPACE;
        // }

        // preprocessingOfInput(input, processed);
        // splitting(processed, args, MAX_ARGS, splitType);

        // if(args[0] == NULL) continue;

        int reverse = 0;

        if(strchr(input, '~')) { // split for reverse pipe
            reverse = 1;
            replaceAll(input, "~", "|");
        } 
        if(strstr(input, "&&")) { // split on && 
            handleConditionalOperators(input, "&&");
            continue;
        } 
        if(strstr(input, "||")) { // split on ||
            handleConditionalOperators(input, "||");
            continue;
        }

        if(strchr(input, '|') || reverse) { // check for the | operator
            pipeHandling(input, reverse);
            // printf("Remaining to execute");
        } else if(strchr(input, ';')) { // check for the semicolon and execute the function 
            executeMultipleCommands(input, ";", 0);
        } else if(strchr(input, '&')) { // check for & and execute the function
            executeMultipleCommands(input, "&", 1);
        } else if(strstr(input, "++")) { // check for the ++ and execute
            handleDoublePlus(input);
        } else {
            preprocessingOfInput(input, processed);
            splittingBySpace(processed,args,MAX_ARGS);
            executionOfCommands(args); // execute the system commands
        }

        // int bgProcess = checkBGProcess(args);

        
        

    }

    free(input); // free up the memory allocated

    return 0;
}