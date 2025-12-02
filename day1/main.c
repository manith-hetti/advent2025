#include <stdio.h> 
#include <stdlib.h> 
#include <curl/curl.h>
#include <string.h>
#include <stdbool.h>

void get_page(const char* url, const char* file_name) {
    CURL* easyhandle = curl_easy_init();
    curl_easy_setopt(easyhandle, CURLOPT_URL, url);
    curl_easy_setopt(easyhandle, CURLOPT_COOKIE, "");

    FILE* file = fopen(file_name, "w");

    curl_easy_setopt(easyhandle, CURLOPT_WRITEDATA, file);

    curl_easy_perform(easyhandle);
    curl_easy_cleanup(easyhandle);

    fclose(file);
}


int turn_dial_part_one(int curr_pos, int rotation, char dir) {
    if (dir == 'R') {
        return abs((curr_pos + rotation) % 100);
    }
    else if (dir == 'L') {
        return abs((curr_pos - rotation) % 100);
    }
    else return -1;
}

int turn_dial_part_two(int curr_pos, int rotation, char dir) {
    int count = 0;
    if (dir == 'R') {
        if ((curr_pos + rotation) >= 100){ 
            count += 1;
            count += abs((curr_pos + rotation)  / 100) + (abs((curr_pos + rotation) % 100) == 0);
            printf("right: %i\n", count);
            return count;
        }
        else return (abs((curr_pos + rotation) % 100)) == 0;
        return 0;
    }
    else if (dir == 'L') {
        if ((curr_pos - rotation) <= 0) {
            count += 1;
            count += abs((curr_pos - rotation) / 100) + (abs((curr_pos - rotation) % 100) == 0);
            printf("left: %i\n", count);
            return count;
        }
        else return abs((curr_pos - rotation) % 100) == 0;
    }
    else return 0;
}


int main() {
    get_page("https://adventofcode.com/2025/day/1/input", "input.txt");
    FILE* file;
    char* line = NULL;
    size_t len = 0;
    ssize_t read;
    int password = 0;
    int curr_val = 50;
    printf("test %i\n", turn_dial_part_two(50, 1000, 'L'));
    printf("test1 %i\n", turn_dial_part_one(50, 1000, 'L'));

    file = fopen("input.txt", "r");
    if (file == NULL) exit (EXIT_FAILURE);

    while ((read = getline(&line, &len, file)) != -1) {
            uint next_pos = turn_dial_part_one(curr_val, atoi(line+1), line[0]);
            password += turn_dial_part_two(curr_val, atoi(line + 1), line[0]); 
            printf("password: %i\n", password);
            curr_val = next_pos;
            }
                
    fclose(file);
    if (line) free(line);
    printf("%i\n", password);
    return 0;
}
