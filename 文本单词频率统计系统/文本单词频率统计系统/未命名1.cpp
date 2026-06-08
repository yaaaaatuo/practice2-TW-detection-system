#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>
#include <locale.h>
#include <windows.h>  

//自定义配置 
const char* STOP_WORDS[] = {
    "的", "是", "了", "在", "我", "有", "和", "就", "都", "要",
    "这", "那", "个", "们", "很", "也", "不", "人", "一", "二",
    "三", "四", "五", "六", "七", "八", "九", "十", "a", "an", "the",
    "is", "are", "was", "were", "and", "or", "of", "to", "in", "on"
};
const int STOP_WORD_COUNT = sizeof(STOP_WORDS) / sizeof(STOP_WORDS[0]);


const char* FILENAME = "test.txt";


typedef struct WordNode {
    char word[100];
    int frequency;
    struct WordNode* next;
} WordNode;

typedef struct {
    WordNode* head;
    int size;
} WordList;

void initList(WordList* list) {
    list->head = NULL;
    list->size = 0;
}

int isStopWord(const char* word) {
    for (int i = 0; i < STOP_WORD_COUNT; i++) {
        if (strcmp(word, STOP_WORDS[i]) == 0) return 1;
    }
    return 0;
}

void preprocessText(char* str) {
    int len = strlen(str);
    int idx = 0;
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)str[i];
        if (isalpha(c)) {
            str[idx++] = tolower(c);
        } else if (isdigit(c) || c == ' ' || (c >= 0x80 && c <= 0xFF)) {
            str[idx++] = c;
        } else {
            str[idx++] = ' ';
        }
    }
    str[idx] = '\0';
}

WordNode* findWord(WordList* list, const char* word) {
    WordNode* p = list->head;
    while (p != NULL) {
        if (strcmp(p->word, word) == 0) return p;
        p = p->next;
    }
    return NULL;
}

void addWord(WordList* list, const char* word) {
    if (strlen(word) == 0 || isStopWord(word)) return;
    WordNode* node = findWord(list, word);
    if (node != NULL) {
        node->frequency++;
    } else {
        WordNode* newNode = (WordNode*)malloc(sizeof(WordNode));
        if (!newNode) { printf("内存分配失败！\n"); return; }
        strcpy(newNode->word, word);
        newNode->frequency = 1;
        newNode->next = list->head;
        list->head = newNode;
        list->size++;
    }
}


int extractWordsFromText(WordList* list, const char* filename) {
   
    FILE* fp = fopen(filename, "r");
    if (!fp) {
       
        wchar_t wFilename[MAX_PATH];
        MultiByteToWideChar(CP_ACP, 0, filename, -1, wFilename, MAX_PATH);
        fp = _wfopen(wFilename, L"r");
    }

    if (!fp) {
        printf("? 错误：无法打开文件：%s\n", filename);
        char cwd[1024];
        if (_getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("?? 当前程序运行目录：%s\n", cwd);
            printf("?? 请检查：\n1. 文件名是否为test.txt（无隐藏后缀）\n2. 文件是否未被其他程序占用\n3. 文件夹权限是否正常\n");
        }
        return 0;
    }

    char buffer[4096];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        preprocessText(buffer);
        char* word = strtok(buffer, " ");
        while (word != NULL) {
            addWord(list, word);
            word = strtok(NULL, " ");
        }
    }
    fclose(fp);
    return 1;
}

void swapNode(WordNode* a, WordNode* b) {
    char tempWord[100];
    int tempFreq;
    strcpy(tempWord, a->word);
    tempFreq = a->frequency;
    strcpy(a->word, b->word);
    a->frequency = b->frequency;
    strcpy(b->word, tempWord);
    b->frequency = tempFreq;
}

void quickSort(WordNode** arr, int left, int right) {
    if (left >= right) return;
    int i = left, j = right;
    WordNode* pivot = arr[(left + right) / 2];
    while (i <= j) {
        while (arr[i]->frequency > pivot->frequency) i++;
        while (arr[j]->frequency < pivot->frequency) j--;
        if (i <= j) {
            swapNode(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSort(arr, left, j);
    if (i < right) quickSort(arr, i, right);
}

void sortList(WordList* list) {
    if (list->size <= 1) return;
    WordNode** arr = (WordNode**)malloc(list->size * sizeof(WordNode*));
    if (!arr) { printf("内存分配失败！\n"); return; }
    WordNode* p = list->head;
    for (int i = 0; i < list->size; i++) {
        arr[i] = p;
        p = p->next;
    }
    quickSort(arr, 0, list->size - 1);
    list->head = arr[0];
    p = list->head;
    for (int i = 1; i < list->size; i++) {
        p->next = arr[i];
        p = p->next;
    }
    p->next = NULL;
    free(arr);
}

int getTotalWordCount(WordList* list) {
    int total = 0;
    WordNode* p = list->head;
    while (p != NULL) {
        total += p->frequency;
        p = p->next;
    }
    return total;
}

void printTop10(WordList* list) {
    int total = getTotalWordCount(list);
    if (total == 0) {
        printf("\n? 文本中无有效单词！\n");
        return;
    }

    printf("\n========================================\n");
    printf("?? 文本单词频率统计结果（Top 10）\n");
    printf("========================================\n");
    printf("排名\t单词\t\t频率\t占比\n");
    printf("----------------------------------------\n");

    WordNode* p = list->head;
    for (int i = 0; i < list->size && i < 10; i++) {
        float ratio = (float)p->frequency / total * 100;
        if (strlen(p->word) < 4) {
            printf("%d\t%s\t\t\t%d\t%.2f%%\n", i + 1, p->word, p->frequency, ratio);
        } else if (strlen(p->word) < 8) {
            printf("%d\t%s\t\t%d\t%.2f%%\n", i + 1, p->word, p->frequency, ratio);
        } else {
            printf("%d\t%s\t%d\t%.2f%%\n", i + 1, p->word, p->frequency, ratio);
        }
        p = p->next;
    }
    printf("========================================\n");
    printf("?? 总单词数（含重复）：%d\n", total);
    printf("?? 不重复单词数：%d\n", list->size);
    printf("========================================\n");
}

void freeList(WordList* list) {
    WordNode* p = list->head;
    while (p != NULL) {
        WordNode* temp = p;
        p = p->next;
        free(temp);
    }
    list->head = NULL;
    list->size = 0;
}

int main() {
    
    SetConsoleOutputCP(CP_ACP);
    setlocale(LC_ALL, "zh-CN");

    WordList list;
    initList(&list);

    printf("?? 文本单词频率统计系统启动中...\n");
    printf("?? 目标文件：%s\n", FILENAME);

    int ret = extractWordsFromText(&list, FILENAME);
    if (!ret) {
        freeList(&list);
        system("pause");
        return 1;
    }

    sortList(&list);
    printTop10(&list);
    freeList(&list);

    system("pause");
    return 0;
}
