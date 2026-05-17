#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LENGTH_COMMAND 300

#define MAX_NO_TASKS 100

#define MAX_LENGTH_TITLE 100
#define MAX_LENGTH_DESCRIPTION 200
#define MAX_LENGTH_TIME 33

#define WEEK_CELL_FIRST_COL_WIDTH 10
#define WEEK_CELL_OTHER_COL_WIDTH 20

enum Status {IN_PROGRESS, DONE, ARCHIVED};
char * status_name[] = {"In Progress", "Done", "Archived"};
enum CommandType {ADD, EDIT, SHOW, DELETE, QUIT, INVALID};
char * command_name[] = {"ADD", "EDIT", "SHOW", "DELETE", "QUIT", "INVALID"};

struct Task {
    int num;
    char title[MAX_LENGTH_TITLE+1];
    char description[MAX_LENGTH_DESCRIPTION+1];
    char time[MAX_LENGTH_TIME+1];
    enum Status status;
};

void printTask(struct Task * task) {
    printf("--------------------------------------------\n");
    printf("Num: #%d. Title: %s\n", task->num, task->title);
    printf("Description: %s\n", task->description);
    printf("Status: %s\n", status_name[task->status]);
    printf("--------------------------------------------\n");
}

void printUnsupportedTime(struct Task * task) {
    printf("----- Show week view -----\n");
    printf("Error: Unsupported time with non-zero minutes: %s\n", task->time);
    printf("In Task:\n");
    printTask(task);
}

// ------ Begin: Student Answer ------
//1
enum CommandType getCommandType(char * command) {
    char *first = (char*)malloc(MAX_LENGTH_COMMAND*sizeof(char));
    strcpy(first,command);
    first = strtok(first," ");
    if (strcmp("Add",first) == 0) return ADD;
    else if (strcmp("Edit",first) == 0) return EDIT;
    else if (strcmp("Show",first) == 0) return SHOW;
    else if (strcmp("Delete",first) == 0) return DELETE;
    else if (strcmp("Quit",first) == 0) return QUIT;
    return INVALID;
}
//2
void getTitleFromAdd(char * command, char * out_title) {
    for (size_t i = 0; i< strlen(command); ++i) {
        if (command[i] == '[') {
            size_t n = 0;
            for (size_t j = i+1; j< strlen(command); ++j) {
                if (command[j] != ']') {
                    out_title[n] = command[j];
                    ++n;
                }
                else if (command[j] == ']') {
                    out_title[n]='\0';
                    break;
                }
            }
            break;
        }
    }
}
void getDescriptionFromAdd(char * command, char * out_description) {
    int count = 0;
    for (size_t i = 0; i< strlen(command); ++i) {
        if (command[i] == '[' && count == 2) {
            size_t n = 0;
            for (size_t j = i+1; j< strlen(command); ++j) {
                if (command[j] != ']') {
                    out_description[n] = command[j];
                    ++n;
                }
                else if (command[j] == ']') {
                    out_description[n]='\0';
                    break;
                }
            }
            break;
        }
        if (command[i] == '[' || command[i] == ']') ++count;
    }
}
void getTimeFromAdd(char * command, char * out_time) {
    int count = 0;
    for (size_t i = 0; i< strlen(command); ++i) {
        if (command[i] == '[' && count == 4) {
            size_t n = 0;
            for (size_t j = i+1; j< strlen(command); ++j) {
                if (command[j] != ']') {
                    out_time[n] = command[j];
                    ++n;
                }
                else if (command[j] == ']') {
                    out_time[n]='\0';
                    break;
                }
            }
            break;
        }
        if (command[i] == '[' || command[i] == ']') ++count;
    }
}
//3

int checkTitle(char * raw_title) {
    if (raw_title[0] == ' ') return 0;
    for (size_t i = 0; i<strlen(raw_title); ++i) {
        if (raw_title[i] != ' ' && raw_title[i] != ',' && raw_title[i] != '-' && raw_title[i] != '.' && raw_title[i] != '/' && raw_title[i] != ':' && raw_title[i] != '|' && !isalnum(raw_title[i])) 
            return i;
    }
    char last = raw_title[strlen(raw_title)-1];
    if (last == ' ') return strlen(raw_title)-1;
    if (strlen(raw_title) > 100) return strlen(raw_title);
    return -1;
}
//4
int checkDescription(char * raw_description) {
    if (raw_description[0] == ' ') return 0;
    for (size_t i = 0; i<strlen(raw_description); ++i) {
        if (raw_description[i] != ' ' && raw_description[i] != ',' && raw_description[i] != '-' && raw_description[i] != '.' && raw_description[i] != '/' && raw_description[i] != ':' && raw_description[i] != '|' && !isalnum(raw_description[i])) 
            return i;
    }
    char last = raw_description[strlen(raw_description)-1];
    if (last == ' ') return strlen(raw_description)-1;
    if (strlen(raw_description) > 200) return strlen(raw_description);
    return -1;
}
int checkTime (char *raw_time) {
    char check2digit[] = "00";
    char checkyear[] ="0000";
    //CHECK DATETIME1
    //Check hour
    check2digit[0]=raw_time[0];
    check2digit[1]=raw_time[1];
    int hour1 = atoi(check2digit);
    if (hour1 < 0 || hour1 > 23) return 1100+hour1;
    //Check minute
    check2digit[0]=raw_time[3];
    check2digit[1]=raw_time[4];
    int minute1 = atoi(check2digit);
    if (minute1 < 0 || minute1 > 59) return 2100+minute1;
    //Check year
    checkyear[0]=raw_time[12];
    checkyear[1]=raw_time[13];
    checkyear[2]=raw_time[14];
    checkyear[3]=raw_time[15];
    int year1 = atoi(checkyear);
    if (year1 < 1000 || year1 > 9999) return 510000+year1;
    //Check month
    check2digit[0]=raw_time[9];
    check2digit[1]=raw_time[10];
    int month1 = atoi(check2digit);
    if (month1 < 1 || month1 > 12) return 4100+month1;
    
    //Check day
    check2digit[0]=raw_time[6];
    check2digit[1]=raw_time[7];
    int day1 = atoi(check2digit);
    if (month1 == 2) {
        if (year1 % 400 == 0 || (year1 % 100 != 0 && year1 % 4 == 0 )) {
            if (day1 < 1 || day1 > 29) return 3100+day1;
        }
        else {
            if (day1 < 1 || day1 > 28) return 3100+ day1;
        }
    }
    else if (month1 == 4 || month1 == 6 || month1 == 9 || month1 ==11) {
        if (day1 < 1 || day1 > 30) return 3100+day1;
    }
    else {
        if (day1 < 1 || day1 > 31) return 3100+day1;
    }
    //CHECK DATETIME2
    //Check hour
    check2digit[0]=raw_time[17];
    check2digit[1]=raw_time[18];
    int hour2 = atoi(check2digit);
    if (hour2 < 0 || hour2 > 23) return 1200+hour2;
    //Check minute
    check2digit[0]=raw_time[20];
    check2digit[1]=raw_time[21];
    int minute2 = atoi(check2digit);
    if (minute2 < 0 || minute2 > 59) return 2200+minute2;
    //Check year
    checkyear[0]=raw_time[29];
    checkyear[1]=raw_time[30];
    checkyear[2]=raw_time[31];
    checkyear[3]=raw_time[32];
    int year2 = atoi(checkyear);
    if (year2 < 1000 || year2 > 9999) return 520000+year2;
    //Check month
    check2digit[0]=raw_time[26];
    check2digit[1]=raw_time[27];
    int month2 = atoi(check2digit);
    if (month2 < 1 || month2 > 12) return 4200+month2;
    
    //Check day
    check2digit[0]=raw_time[23];
    check2digit[1]=raw_time[24];
    int day2 = atoi(check2digit);
    if (month2 == 2) {
        if (year2 % 400 == 0 || (year2 % 100 != 0 && year2 % 4 == 0 )) {
            if (day2 < 1 || day2 > 29) return 3200+day2;
        }
        else {
            if (day2 < 1 || day2 > 28) return 3200+day2;
        }
    }
    else if (month2 == 4 || month2 == 6 || month2 == 9 || month2 == 11) {
        if (day2 < 1 || day2 > 30) return 3200+day2;
    }
    else {
        if (day2 < 1 || day2 > 31) return 3200+day2;
    }
    //COMPARE DATETIME1 AND DATETIME2
    if (year1>year2) return 0;
    else if (year1<year2) return -1;
    else { 
        if (month1>month2) return 0;
        else if (month1<month2) return -1;
        else {
            if (day1>day2) return 0;
            else if (day1<day2) return -1;
            else {
                if (hour1>hour2) return 0;
                else if (hour1<hour2) return -1;
                else {
                    if (minute1>minute2) return 0;
                    else return -1;
                }
            }
        }
    }
}
//6
void getTitleFromEdit(char * command, char * out_title) {
    for (size_t i = 15, j = 0; i< strlen(command); ++i, ++j) {
        if (command[i] != ']') out_title[j] = command[i];
        else out_title[j] = '\0';
    }
}
void getDescriptionFromEdit(char * command, char * out_description) {
    for (size_t i = 21, j = 0; i< strlen(command); ++i, ++j) {
        if (command[i] != ']') out_description[j] = command[i];
        else out_description[j] = '\0';
    }
}
void getTimeFromEdit(char * command, char * out_time) {
    for (size_t i = 14, j = 0; i< strlen(command); ++i, ++j) {
        if (command[i] != ']') out_time[j] = command[i];
        else out_time[j] = '\0';
    }
}
//7
int getNumFromCommand(char * command) {
    char tmp[4];
    for (size_t i = 0; i<strlen(command); ++i) {
        if (command[i] == '#') {
            if (command[i+1] == ' ') return -1;
            int k = 0;
            for (size_t j = i+1; j < strlen(command); ++j) {
                if (command[j] >= '0' && command[j] <= '9') {
                    tmp[k] = command[j];
                    ++k;
                }
                else {
                    tmp[k] = '\0';
                    break;
                }
            }
            int num = atoi(tmp);
            if (num >= 1) return num;
            else return 0;
        }
    }
    return -1;
    
}
//8
int getFieldFromEdit(char * edit_cmd) {
    char field[20];
    int j = 0;
    int n = 0;
    for (size_t i = 0; i<strlen(edit_cmd); ++i) {
        if (edit_cmd[i] != ':' && n >=2) {
            field[j] = edit_cmd[i];
            ++j;
        }
        if (edit_cmd[i] == ' ') ++n;
        if (edit_cmd[i] == ':')
        {
            field[j] = '\0';
            break;
        } 
    }
    if (strcmp(field,"title") == 0) return 1;
    else if (strcmp(field,"description") == 0) return 2;
    else if (strcmp(field,"time") == 0) return 3;
    else if (strcmp(field,"status") == 0) return 4;
    return 0;
}
//9
enum Status getStatusFromEdit(char * edit_cmd) {
    for (int i = 0; i<strlen(edit_cmd); ++i) {
        if (edit_cmd[i] == '[') {
            if (edit_cmd[i+1] == 'i' || edit_cmd[i+1] == 'I') return IN_PROGRESS;
            if (edit_cmd[i+1] == 'd' || edit_cmd[i+1] == 'D') return DONE;
            if (edit_cmd[i+1] == 'a' || edit_cmd[i+1] == 'A') return ARCHIVED;
        }
    }
}
//10
void printAllTasks(struct Task * array_tasks, int no_tasks) {
    for (int i = 0; i<no_tasks; ++i) {
        printTask(&array_tasks[i]);
    }
}
//11
void printTaskByNum(struct Task * array_tasks, int no_tasks, int num) {
    for (int i = 0; i<no_tasks; ++i) {
        if (array_tasks[i].num == num) printTask(&array_tasks[i]);
    }
}
//12
void printHeadTasks(struct Task * array_tasks, int no_tasks, int quan) {
    if (no_tasks<=quan) {
        for (int i = 0; i<no_tasks; ++i) {
            printTask(&array_tasks[i]);
        }
    }
    else {
        for (int i = 0; i<quan; ++i) {
            printTask(&array_tasks[i]);
        }
    }
}
//13
void printTailTasks(struct Task * array_tasks, int no_tasks,int quan) {
    if (no_tasks<=quan) {
        for (int i = 0; i<no_tasks; ++i) {
            printTask(&array_tasks[i]);
        }
    }
    else {
        int j = no_tasks-quan;
        for (int i = j; i<no_tasks; ++i) {
            printTask(&array_tasks[i]);
        }
    }
}
//14
void printFilteredTasksByTitle(struct Task * array_tasks, int no_tasks, char * filter_title) {
    for (int i = 0; i<no_tasks; ++i) {
        char *tmp = strstr(array_tasks[i].title, filter_title);
        if (tmp != NULL)
            printTask(&array_tasks[i]);
    }
}
//15
void printFilteredTasksByDescription(struct Task * array_tasks, int no_tasks, char * filter_description) {
    for (int i = 0; i<no_tasks; ++i) {
        char *tmp = strstr(array_tasks[i].description, filter_description);
        if (tmp != NULL)
            printTask(&array_tasks[i]);
    }
}
//16
void printFilteredTasksByStatus(struct Task * array_tasks, int no_tasks, enum Status filter_status) {
    for (int i = 0; i<no_tasks; ++i) {
        if (array_tasks[i].status == filter_status) {
            printTask(&array_tasks[i]);
        }
    }
}
//17
bool addTask(struct Task * array_tasks, int no_tasks, char * new_title, char * new_description, char * new_time) {
    if (no_tasks < MAX_NO_TASKS) {
        strcpy(array_tasks[no_tasks].title,new_title); 
        strcpy(array_tasks[no_tasks].description,new_description); 
        strcpy(array_tasks[no_tasks].time,new_time); 
        array_tasks[no_tasks].num = no_tasks+1;
        array_tasks[no_tasks].status = IN_PROGRESS;
        ++no_tasks;
        return true;
    }
    else return false;
}
//18
bool deleteTask(struct Task * array_tasks, int no_tasks, int num) {
    if (num <= no_tasks) {
        for (int i = 0; i < no_tasks; ++i) {
            if (array_tasks[i].num == num) {
                for (int j = i ; j<no_tasks; ++j) {
                    strcpy(array_tasks[j].title,array_tasks[j+1].title);
                    strcpy(array_tasks[j].description,array_tasks[j+1].description);
                    strcpy(array_tasks[j].time,array_tasks[j+1].time);
                    array_tasks[j].status = array_tasks[j+1].status;
                }
                array_tasks[no_tasks-1].num = 0;
                --no_tasks;
                break;
            }
        }
        return true;
    }
    else return false;
}
//19
void getline1(struct Task * array_tasks, int i) {
    char line1[WEEK_CELL_OTHER_COL_WIDTH+1];
    line1[0] = '#';
    line1[1] = '1'+i;
    line1[2] = '|';
    line1[3] = array_tasks[i].time[0];
    line1[4] = array_tasks[i].time[1];
    line1[5] = ':';
    line1[6] = array_tasks[i].time[3];
    line1[7] = array_tasks[i].time[4];
    line1[8] = '-';
    line1[9] = array_tasks[i].time[17];
    line1[10] = array_tasks[i].time[18];
    line1[11] = ':';
    line1[12] = array_tasks[i].time[20];
    line1[13] = array_tasks[i].time[21];
    line1[14] = '\0';
    printf("|");
    printf("   %s   |",line1);
}

void getline2(struct Task * array_tasks, int i) {
    printf("|");
        char line2[WEEK_CELL_OTHER_COL_WIDTH+1];
        if(strlen(array_tasks[i].title) <= WEEK_CELL_OTHER_COL_WIDTH) printf("%*s%s%*s|",(20-strlen(array_tasks[i].title))/2," ", array_tasks[i].title, 20-strlen(array_tasks[i].title)-(20-strlen(array_tasks[i].title))/2," ");

        else {
            for (int j = 0; j<17; ++j) {
                line2[j] = array_tasks[i].title[j];
            }
            line2[17] = '.';
            line2[18] = '.';
            line2[19] = '.';
            line2[20] = '\0';
            printf("%s|",line2);
        }  
}

void draw_first_col() {
    printf("|          |");
}
void draw_col() {
    printf("|                    |");
}
void draw_line_with_time(int in_time) {
    for (int ln = 0; ln <= 12 ; ++ln) {
        if (ln == 3) {
            printf("%02d:00",in_time);
            ln +=5;
        }
        else printf("-");
    }
}
void draw_line() {
    for (int i = 0; i<22; ++i) printf("-");
}
void open_line() {
    printf("-                    -");
}
void draw_days_of_the_week(int in_year, int in_month, int in_date, int in_max_days) {
    for (int days = 0; days < 166; ++days) printf("-");
    printf("\n");
    for (int days = 0; days < 166; ++ days) {
        if (days == 4) {
            printf("%4d",in_year);
            days += 4;
        }
        if (days == 21) {
            printf("MON");
            days += 3;
        }
        if (days == 44) {
            printf("TUE");
            days += 3;
        }
        if (days == 65) {
            printf("WED");
            days += 3;
        }
        if (days == 87) {
            printf("THU");
            days += 3;
        }
        if (days == 109) {
            printf("FRI");
            days += 3;
        }
        if (days == 131) {
            printf("SAT");
            days += 3;
        }
        if (days == 153) {
            printf("SUN");
            days += 3;
        }
        if (days == 0 || days == 11 || days == 12 || days == 33 || days == 34 || days == 55 || days == 56 || days == 77 || days == 78 || days == 99 || days == 100 || days == 121 || days == 122 || days == 143 || days == 144 || days == 165) printf("|");
        else printf(" ");
    }
    printf("\n");
    for (int days = 0; days < 166; ++ days) {
        if (in_date > in_max_days) {
            in_date = 1;
            ++in_month;
            if (in_month > 12) {
                in_month = 1;
            }
        }
        
        if (days == 20) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        else if (days == 43) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        else if (days == 64) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        else if (days == 86) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        else if (days == 108) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        else if (days == 130) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        else if (days == 152) {
            printf("%02d/%02d", in_date,in_month);
            days += 5;
            ++in_date;
        }
        if (days == 0 || days == 11 || days == 12 || days == 33 || days == 34 || days == 55 || days == 56 || days == 77 || days == 78 || days == 99 || days == 100 || days == 121 || days == 122 || days == 143 || days == 144 || days == 165) printf("|");
        else printf(" ");
    }
    printf("\n");
    for (int days = 0; days < 166 ; ++days) printf("-");
    printf("\n");
}
int checkTask(struct Task *array_tasks, int no_tasks) {
    for (int i = 0; i< no_tasks; ++i) {
        if (array_tasks[i].time[3] != '0' || array_tasks[i].time[4] != '0' || array_tasks[i].time[20] != '0' || array_tasks[i].time[21] != '0') {  
            return i;
        }          
    }
return -1;
}
int printWeekTime(struct Task * array_tasks, int no_tasks,char * date) {
    //FIRST ROW
    int a = checkTask(array_tasks,no_tasks);
    if (a != -1) {
        printUnsupportedTime(&array_tasks[a]);
    }
    else if (a == -1) {
    char datecopy[sizeof(date)];
    char *strday, *strdate, *strmonth, *stryear;
    strday = strtok(date, "/");
    strdate = strtok(NULL, "/");
    strmonth = strtok(NULL, "/");
    stryear = strtok(NULL, "/");
    int mydate, mymonth, myyear;
    mydate = atoi(strdate);
    mymonth = atoi(strmonth);
    myyear = atoi(stryear);
    int monday_date = 0;
    int first_date = 0;
    int max_days = 0;
    if (strcmp(strday,"mon") == 0) monday_date = mydate;
    else if (strcmp(strday,"tue") == 0) monday_date = mydate-1;
    else if (strcmp(strday,"wed") == 0) monday_date = mydate-2;
    else if (strcmp(strday,"thu") == 0) monday_date = mydate-3;
    else if (strcmp(strday,"fri") == 0) monday_date = mydate-4;
    else if (strcmp(strday,"sat") == 0) monday_date = mydate-5;
    else if (strcmp(strday,"sun") == 0) monday_date = mydate-6;
    if (monday_date <= 0) {
        if (myyear%4 == 0 && (myyear%100 != 0 || myyear%400 == 0) && mymonth == 3) {
            max_days = 29;
            first_date = max_days + monday_date;
            if (mymonth == 1) mymonth = 12;
            else --mymonth;
        }
        else if ((myyear%4 != 0 || (myyear%100 == 0 && myyear%400 != 0)) && mymonth == 3) {
            max_days = 28;
            first_date = max_days + monday_date;
            if (mymonth == 1) mymonth = 12;
            else --mymonth;
        }
        else if (mymonth == 5 || mymonth == 7 || mymonth == 10 || mymonth == 12) {
            max_days = 30;
            first_date = max_days + monday_date;
            --mymonth;
        }
        else if (mymonth == 1 || mymonth == 2 || mymonth == 4 || mymonth == 6 || mymonth == 8 || mymonth == 9 || mymonth == 11) {
            max_days = 31;
            first_date = max_days + monday_date;
            if (mymonth == 1) mymonth = 12;
            else --mymonth;
        }
    } 
    else {
        first_date=monday_date;
        if (myyear % 4 == 0 && (myyear % 400 == 0 || myyear % 100 != 0)) {
            if (mymonth == 2 ) max_days = 29;
            else if (mymonth == 4 || mymonth == 6 || mymonth == 9 || mymonth == 11) max_days = 30;
            else max_days = 31;
        }
        else {
            if (mymonth == 2) max_days = 28;
            else if (mymonth == 4 || mymonth == 6 || mymonth == 9 || mymonth == 11) max_days = 30;
            else max_days = 31;
        }
    }
    draw_days_of_the_week(myyear,mymonth,first_date,max_days);
    //OTHER ROWS
    char unline[] = "0000000";
    char hour[3];
    char end[3];
    char dayof[3];
    char monthstr[3];
    char checkyear[5];
    for (int i = 0; i<24; ++i) {
        draw_line_with_time(i);
        for (int f = 0; f<7; ++f) {
            if (unline[f] == '0') draw_line();
            else {
                open_line();
                unline[f] = unline[f]-'0'-1;
            }
        }
        printf("\n");
        draw_first_col();
        int copymonth = mymonth;
        int tmp=first_date;
        for (int y = 0; y<7; ++y) {
            int count = 0;
            for (int q = 0; q < no_tasks; ++q) {
                hour[0] = array_tasks[q].time[0];
                hour[1] = array_tasks[q].time[1];
                hour[2] = '\0';
                dayof[0] = array_tasks[q].time[6];
                dayof[1] = array_tasks[q].time[7];
                dayof[2] = '\0';
                monthstr[0] = array_tasks[q].time[9];
                monthstr[1] = array_tasks[q].time[10];
                monthstr[2] = '\0';
                int monthof = atoi(monthstr);
                checkyear[0] = array_tasks[q].time[12];
                checkyear[1] = array_tasks[q].time[13];
                checkyear[2] = array_tasks[q].time[14];
                checkyear[3] = array_tasks[q].time[15];
                checkyear[4] = '\0';
               
                if (monthof == copymonth && tmp == atoi(dayof) && atoi(hour) == i && atoi(checkyear) == myyear) {   
                    getline1(array_tasks,q);
                    count++;
                    break;
                }                
            }      
            if (count == 0) draw_col();
            ++tmp;
            if (tmp > max_days) {
                    tmp = 1;
                    copymonth++;
                    if (copymonth > 12) copymonth = 1;
                }
        }
        printf("\n");
        draw_first_col();
        copymonth = mymonth;
        tmp=first_date;
        for (int y = 0; y<7; ++y) {       
            int count = 0;
            for (int q = 0; q < no_tasks; ++q) {
                hour[0] = array_tasks[q].time[0];
                hour[1] = array_tasks[q].time[1];
                hour[2] = '\0';
                dayof[0] = array_tasks[q].time[6];
                dayof[1] = array_tasks[q].time[7];
                dayof[2] = '\0';
                monthstr[0] = array_tasks[q].time[9];
                monthstr[1] = array_tasks[q].time[10];
                monthstr[2] = '\0';
                end[0] = array_tasks[q].time[17];
                end[1] = array_tasks[q].time[18];
                end[2] = '\0';
                checkyear[0] = array_tasks[q].time[12];
                checkyear[1] = array_tasks[q].time[13];
                checkyear[2] = array_tasks[q].time[14];
                checkyear[3] = array_tasks[q].time[15];
                checkyear[4] = '\0';
                int monthof = atoi(monthstr);
                if (monthof == copymonth && tmp == atoi(dayof) && atoi(hour) == i && atoi(checkyear) == myyear) {  
                    if (atoi(end)-atoi(hour) > 1) {
                        unline[y] = (atoi(end)-atoi(hour)-1+'0');
                    }
                    getline2(array_tasks,q);
                    count++;
                    break;
                }                
            }      
            if (count == 0) draw_col();
            ++tmp;
            if (tmp > max_days) {
                    tmp = 1;
                    copymonth++;
                    if (copymonth > 12) copymonth = 1;
                }
        }
        printf("\n");
        printf("------------");
        for (int f = 0; f<7; ++f) {
            if (unline[f] == '0') draw_line();
            else {
                open_line();
                unline[f] = unline[f]+'0';
            }
        }
        printf("\n");   
    }
}
return a;
}

// Other functions

// ------ End: Student Answer ------

void runTodoApp() {
    // Example of command Add
    char command[MAX_LENGTH_COMMAND+1];
    
    while (true) {
        // Sample input:
        // Add [Course Intro to Programming] [Room 701-H6] [07:00|01/10/2023-12:00|01/10/2023]
        fgets(command, MAX_LENGTH_COMMAND+1, stdin);
        command[strlen(command)-1] = '\0';

        enum CommandType commandType = getCommandType(command);
        printf("Command     : %s\n", command);
        printf("Command type: %s\n", command_name[commandType]);

        break;  // only one loop for simple test
                // actual app will break when encounter QUIT command
    }
}

int main() {
    printf("----- Sample testcase 21 -----\n");
    printf("Test printWeekTime:\n");
    struct Task array_tasks[7] = {
        {1, "test1", "Room 701-H6 - orange", "00:00|28/02/2023-03:00|28/02/2023", IN_PROGRESS},
        {2, "test2", "Room 701-H6 - apple", "00:00|29/02/2023-03:00|29/02/2023", IN_PROGRESS},
        {3, "test3", "Room 701-H6 - orange", "00:00|01/03/2023-03:00|01/03/2023", IN_PROGRESS},
        {4, "test4", "Room 701-H6 - orange", "09:00|29/01/2023-12:00|29/01/2023", IN_PROGRESS},
        {5, "test5", "Room 701-H6 - banana", "07:00|03/02/2023-12:00|03/02/2023", DONE},
        {6, "test6", "Room 701-H6 - banana", "07:00|06/01/2023-12:00|06/01/2023", DONE},
        {7, "test7", "Room 701-H6 - banana", "07:00|02/12/2023-12:00|02/12/2023", DONE},
    };

    int no_tasks = 7;
    char date[] = "wed/30/02/2023";
    int code = printWeekTime(array_tasks, no_tasks, date);
    if (code != -1) {
        printf("Unsupported task at index: %d\n", code);
    }
}
