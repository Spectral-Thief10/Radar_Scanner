#include "imports.h"

#define MAX_LINE_SIZE 256
#define FILE_PATH "C:/Users/Cameron Rodgers/Downloads/FileSorter/radar_scans/"

// Struct for storing scanner data
typedef struct{
    int ScanNumber;
    int TargetID;
    int X;
    int Y;
} Tracks;

// Puts the identifying information into a struct
// Returns the data from the line as a struct
Tracks structConverter(char *line){
    Tracks *track = (Tracks *)malloc(sizeof(Tracks));
    char num[100];
    int count = 0;
    int numIndex = 0;
    for(int i = 0; line[i] != '\0';i++){
        if(line[i]==','){
            if(count == 0){
                track->ScanNumber=atoi(num);
                
            }
            else if(count == 1){
                track->TargetID=atoi(num);
            }
            else if(count == 2){
                track->X=atoi(num);
            }
            char tmp[100];
            memcpy(num,tmp,100);
            count++;
            numIndex = 0;
        }
        else{
            num[numIndex] = line[i];
            numIndex++;
        }
    }
    track->Y=atoi(num);
    printf("Scans: %d ID: %d, X: %d, Y:%d\n",track->ScanNumber,track->TargetID,track->X,track->Y);
    return *track;

}

// main method
int main(int argc, char *argv[]){
    WIN32_FIND_DATA data;
    HANDLE handle = INVALID_HANDLE_VALUE;
    handle = FindFirstFile("C:/Users/Cameron Rodgers/Downloads/FileSorter/radar_scans/*",&data);

    // initial check to make sure handle is working
    if(handle == INVALID_HANDLE_VALUE){
        printf("Invalid handle.");
        return 1;
    }
    
    // iterating over the files
    while(FindNextFile(handle,&data) != 0){
        // skips first two . and .. files
        if(strcmp(data.cFileName,".") != 0 && strcmp(data.cFileName,"track1_straight_lines.txt") == 0){
            // reading lines of text from files
            char *fileName = malloc(sizeof(FILE_PATH)+sizeof(data.cFileName));
            strcpy(fileName,FILE_PATH);
            strcat(fileName,data.cFileName);
            FILE *file = fopen(fileName, "r");
            char buffer[MAX_LINE_SIZE];

            while(fgets(buffer,sizeof(buffer),file)!=NULL){
                if(strcmp(buffer,"\n")!=0){
                    // gets the track data in a struct
                    Tracks track = structConverter(buffer);
                    

                }
                
            }


        }
    }
    

    return 0;
}
