#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 1000
void toLowerCase(char str[]) {
    for(int i = 0; str[i] != '\0'; i++)
        str[i] = tolower(str[i]);
}
int countCaps(char str[]) {
    int count = 0;
    for(int i = 0; str[i] != '\0'; i++)
        if(isupper(str[i]))
            count++;
    return count;
}
int countDigits(char str[]) {
    int count = 0;
    for(int i = 0; str[i] != '\0'; i++)
        if(isdigit(str[i]))
            count++;
    return count;
}
int hasRepeatedChars(char str[]) {
    for(int i = 0; str[i+3] != '\0'; i++) {
        if(str[i] == str[i+1] && 
           str[i] == str[i+2] && 
           str[i] == str[i+3])
            return 1;
    }
    return 0;
}

int main() {
    char message[MAX];
    char original[MAX];
    int score = 0;
    char *keywords[] = {
        "urgent", "lottery", "winner", "free money",
        "claim now", "click here", "verify account",
        "bank details", "limited offer", "act now",
        "congratulations", "password", "otp",
        "investment", "crypto", "prize"
    };
    int keywordCount = sizeof(keywords) / sizeof(keywords[0]);
    printf("Enter message to analyze:\n");
    fgets(message, MAX, stdin);
    strcpy(original, message);

    toLowerCase(message);

    for(int i = 0; i < keywordCount; i++) {
        if(strstr(message, keywords[i]) != NULL)
            score += 3; 
    }

    if(strstr(message, "http://") || strstr(message, "https://"))
        score += 4;

    int digits = countDigits(message);
    if(digits > 5)
        score += 2;

    int caps = countCaps(original);
    int length = strlen(original);
    if(length > 0 && (caps * 100 / length) > 40)
        score += 2;

    if(hasRepeatedChars(original))
        score += 2;

    int probability = (score * 10);
    if(probability > 100)
        probability = 100;

    printf("\nAI Scam Score: %d\n", score);
    printf("Scam Probability: %d%%\n", probability);

    if(probability >= 70)
        printf("Result: HIGH RISK - Likely Scam\n");
    else if(probability >= 40)
        printf("Result: MEDIUM RISK - Suspicious\n");
    else
        printf("Result: LOW RISK - Probably Safe\n");

    return 0;
}

