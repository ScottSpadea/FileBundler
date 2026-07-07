#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>

#ifdef _WIN32
    #include <windows.h>
    #define DIR_SEP '\\'
    #define DIR_SEP_STR "\\"
    #define strcasecmp _stricmp
#else
    #include <dirent.h>
    #include <sys/stat.h>
    #include <unistd.h>
    #define DIR_SEP '/'
    #define DIR_SEP_STR "/"
#endif

#define MAX_PATH_LEN 8192
#define OUTPUT_FILENAME "File_List.txt"
#define IGNORE_FILENAME "ignore.txt"

/* Dynamic string list */
typedef struct {
    char **items;
    int count;
    int capacity;
} StringList;

void InitStringList(StringList *list) {
    list->count = 0;
    list->capacity = 16;
    list->items = malloc(sizeof(char *) * list->capacity);
}

void AppendString(StringList *list, const char *str) {
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        list->items = realloc(list->items, sizeof(char *) * list->capacity);
    }
    list->items[list->count] = malloc(strlen(str) + 1);
    strcpy(list->items[list->count], str);
    list->count++;
}

void FreeStringList(StringList *list) {
    for (int i = 0; i < list->count; i++) free(list->items[i]);
    free(list->items);
    list->items = NULL;
    list->count = list->capacity = 0;
}

int CompareStrings(const void *a, const void *b) {
    return strcasecmp(*(const char **)a, *(const char **)b);
}

int ContainsString(StringList *list, const char *str) {
    for (int i = 0; i < list->count; i++)
        if (strcasecmp(list->items[i], str) == 0) return 1;
    return 0;
}

/* Check if a relative path is in the ignore list */
int IsIgnored(StringList *ignores, const char *relPath) {
    if (!ignores) return 0;
    if (relPath[0] == '\0') return 0;
    return ContainsString(ignores, relPath);
}

int IsTextOrSourceFile(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (!dot) return 0;
    if (strcasecmp(dot, ".txt") == 0) return 1;
    if (strcasecmp(dot, ".c") == 0) return 1;
    if (strcasecmp(dot, ".h") == 0) return 1;
    if (strcasecmp(dot, ".bat") == 0) return 1;
    if (strcasecmp(dot, ".cmd") == 0) return 1;
    if (strcasecmp(dot, ".sh") == 0) return 1;
    if (strcasecmp(dot, ".ps1") == 0) return 1;
    if (strcasecmp(dot, ".md") == 0) return 1;
    return 0;
}

/* Dump content of a single file to the output, with commented title */
void DumpFileContent(FILE *out, const char *relPath, const char *fullAbsPath) {
    fprintf(out, "\n\n// File: %s\n", relPath);
    FILE *src = fopen(fullAbsPath, "r");
    if (src == NULL) {
        fprintf(out, "// ERROR: Could not open file\n\n");
        return;
    }
    char line[1024];
    while (fgets(line, sizeof(line), src)) {
        fputs(line, out);
    }
    fclose(src);
    fprintf(out, "\n// -- EOF --\n");
}

/*
 * Recursively scan and collect, respecting the ignore list.
 */
void EnumerateDirectory(const char *absPath, const char *relPath,
                        StringList *ignores,
                        StringList *dirsWithFiles,
                        StringList *rootFiles,
                        StringList *subdirFiles,
                        StringList *targetSubdirFiles,
                        StringList *targetRootFiles) {

#ifdef _WIN32
    char searchPath[MAX_PATH_LEN];
    snprintf(searchPath, sizeof(searchPath), "%s\\*", absPath);
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(searchPath, &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0)
            continue;

        char entryRelPath[MAX_PATH_LEN];
        if (relPath[0] == '\0')
            snprintf(entryRelPath, sizeof(entryRelPath), "%s", fd.cFileName);
        else
            snprintf(entryRelPath, sizeof(entryRelPath), "%s\\%s", relPath, fd.cFileName);

        /* Skip the output file itself if it exists at root */
        if (relPath[0] == '\0' && strcmp(fd.cFileName, OUTPUT_FILENAME) == 0)
            continue;

        if (IsIgnored(ignores, entryRelPath))
            continue;

        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            char subAbsPath[MAX_PATH_LEN];
            snprintf(subAbsPath, sizeof(subAbsPath), "%s\\%s", absPath, fd.cFileName);
            EnumerateDirectory(subAbsPath, entryRelPath,
                               ignores,
                               dirsWithFiles, rootFiles, subdirFiles,
                               targetSubdirFiles, targetRootFiles);
        } else {
            /* It's a file */
            if (strchr(entryRelPath, '\\') == NULL) {
                AppendString(rootFiles, entryRelPath);
                if (IsTextOrSourceFile(fd.cFileName))
                    AppendString(targetRootFiles, entryRelPath);
            } else {
                AppendString(subdirFiles, entryRelPath);
                if (IsTextOrSourceFile(fd.cFileName))
                    AppendString(targetSubdirFiles, entryRelPath);

                char dirPath[MAX_PATH_LEN];
                const char *lastSlash = strrchr(entryRelPath, '\\');
                size_t len = lastSlash - entryRelPath;
                strncpy(dirPath, entryRelPath, len);
                dirPath[len] = '\0';
                if (!ContainsString(dirsWithFiles, dirPath))
                    AppendString(dirsWithFiles, dirPath);
            }
        }
    } while (FindNextFileA(hFind, &fd));
    FindClose(hFind);

#else   /* Linux / Unix */

    DIR *dir = opendir(absPath);
    if (!dir) return;

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char entryRelPath[MAX_PATH_LEN];
        if (relPath[0] == '\0')
            snprintf(entryRelPath, sizeof(entryRelPath), "%s", entry->d_name);
        else
            snprintf(entryRelPath, sizeof(entryRelPath), "%s/%s", relPath, entry->d_name);

        /* Skip the output file itself if it exists at root */
        if (relPath[0] == '\0' && strcmp(entry->d_name, OUTPUT_FILENAME) == 0)
            continue;

        if (IsIgnored(ignores, entryRelPath))
            continue;

        char subAbsPath[MAX_PATH_LEN];
        snprintf(subAbsPath, sizeof(subAbsPath), "%s/%s", absPath, entry->d_name);

        struct stat st;
        if (stat(subAbsPath, &st) != 0) continue;

        if (S_ISDIR(st.st_mode)) {
            EnumerateDirectory(subAbsPath, entryRelPath,
                               ignores,
                               dirsWithFiles, rootFiles, subdirFiles,
                               targetSubdirFiles, targetRootFiles);
        } else {
            /* It's a file */
            if (strchr(entryRelPath, '/') == NULL) {
                AppendString(rootFiles, entryRelPath);
                if (IsTextOrSourceFile(entry->d_name))
                    AppendString(targetRootFiles, entryRelPath);
            } else {
                AppendString(subdirFiles, entryRelPath);
                if (IsTextOrSourceFile(entry->d_name))
                    AppendString(targetSubdirFiles, entryRelPath);

                char dirPath[MAX_PATH_LEN];
                const char *lastSlash = strrchr(entryRelPath, '/');
                size_t len = lastSlash - entryRelPath;
                strncpy(dirPath, entryRelPath, len);
                dirPath[len] = '\0';
                if (!ContainsString(dirsWithFiles, dirPath))
                    AppendString(dirsWithFiles, dirPath);
            }
        }
    }
    closedir(dir);
#endif
}

/* Get the directory where the executable resides */
int GetExeDirectory(char *buf, size_t size, const char *argv0) {
#ifdef _WIN32
    if (GetModuleFileNameA(NULL, buf, (DWORD)size) == 0)
        return 0;
    char *lastSlash = strrchr(buf, '\\');
    if (lastSlash) *lastSlash = '\0';
    return 1;
#else
    ssize_t len = readlink("/proc/self/exe", buf, size - 1);
    if (len != -1) {
        buf[len] = '\0';
        char *lastSlash = strrchr(buf, '/');
        if (lastSlash) *lastSlash = '\0';
        return 1;
    }
    if (argv0 && argv0[0] != '\0') {
        strncpy(buf, argv0, size - 1);
        buf[size - 1] = '\0';
        char *lastSlash = strrchr(buf, '/');
        if (lastSlash) *lastSlash = '\0';
        else {
            if (getcwd(buf, size) == NULL) return 0;
        }
        return 1;
    }
    return 0;
#endif
}

/* Load ignore entries from a file (one relative path per line, empty lines ignored) */
void LoadIgnoreFile(const char *ignorePath, StringList *ignores) {
    FILE *f = fopen(ignorePath, "r");
    if (!f) return;

    char line[MAX_PATH_LEN];
    while (fgets(line, sizeof(line), f)) {
        size_t len = strlen(line);
        while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r'))
            line[--len] = '\0';
        if (len == 0 || line[0] == '#') continue;
        AppendString(ignores, line);
    }
    fclose(f);
}

int main(int argc, char *argv[]) {
    char exeDir[MAX_PATH_LEN];
    if (!GetExeDirectory(exeDir, sizeof(exeDir), argv[0])) {
        printf("Error: Could not determine executable directory.\n");
        return 1;
    }

    /* Allocate outputPath dynamically */
    int outLen = snprintf(NULL, 0, "%s" DIR_SEP_STR "%s", exeDir, OUTPUT_FILENAME);
    char *outputPath = malloc(outLen + 1);
    if (!outputPath) {
        perror("malloc");
        return 1;
    }
    snprintf(outputPath, outLen + 1, "%s" DIR_SEP_STR "%s", exeDir, OUTPUT_FILENAME);

    /* Allocate ignorePath dynamically */
    int ignLen = snprintf(NULL, 0, "%s" DIR_SEP_STR "%s", exeDir, IGNORE_FILENAME);
    char *ignorePath = malloc(ignLen + 1);
    if (!ignorePath) {
        perror("malloc");
        free(outputPath);
        return 1;
    }
    snprintf(ignorePath, ignLen + 1, "%s" DIR_SEP_STR "%s", exeDir, IGNORE_FILENAME);

    /* Load ignore list */
    StringList ignores;
    InitStringList(&ignores);
    LoadIgnoreFile(ignorePath, &ignores);
    free(ignorePath);

    if (ignores.count > 0) {
        printf("Loaded %d ignore entries from %s\n", ignores.count, IGNORE_FILENAME);
    }

    StringList dirsWithFiles, rootFiles, subdirFiles;
    StringList targetSubdirFiles, targetRootFiles;
    InitStringList(&dirsWithFiles);
    InitStringList(&rootFiles);
    InitStringList(&subdirFiles);
    InitStringList(&targetSubdirFiles);
    InitStringList(&targetRootFiles);

    printf("Scanning directory: %s\n", exeDir);
    EnumerateDirectory(exeDir, "",
                       &ignores,
                       &dirsWithFiles,
                       &rootFiles,
                       &subdirFiles,
                       &targetSubdirFiles,
                       &targetRootFiles);

    qsort(dirsWithFiles.items, dirsWithFiles.count, sizeof(char *), CompareStrings);
    qsort(subdirFiles.items, subdirFiles.count, sizeof(char *), CompareStrings);
    qsort(rootFiles.items, rootFiles.count, sizeof(char *), CompareStrings);
    qsort(targetSubdirFiles.items, targetSubdirFiles.count, sizeof(char *), CompareStrings);
    qsort(targetRootFiles.items, targetRootFiles.count, sizeof(char *), CompareStrings);

    FILE *out = fopen(outputPath, "w");
    if (out == NULL) {
        printf("Error: Could not create output file '%s'.\n", outputPath);
        free(outputPath);
        FreeStringList(&ignores);
        return 1;
    }

    /* 1. Directory/file listing */
    for (int i = 0; i < dirsWithFiles.count; i++)
        fprintf(out, "%s" DIR_SEP_STR "\n", dirsWithFiles.items[i]);

    for (int i = 0; i < subdirFiles.count; i++)
        fprintf(out, "%s\n", subdirFiles.items[i]);

    for (int i = 0; i < rootFiles.count; i++)
        fprintf(out, "%s\n", rootFiles.items[i]);

    fprintf(out, "\n");

    /* 2. Contents of all text/source files */
    for (int i = 0; i < targetSubdirFiles.count; i++) {
        int len = snprintf(NULL, 0, "%s" DIR_SEP_STR "%s", exeDir, targetSubdirFiles.items[i]);
        char *absPath = malloc(len + 1);
        if (absPath) {
            snprintf(absPath, len + 1, "%s" DIR_SEP_STR "%s", exeDir, targetSubdirFiles.items[i]);
            DumpFileContent(out, targetSubdirFiles.items[i], absPath);
            free(absPath);
        } else {
            fprintf(stderr, "Memory allocation failed for path, skipping file: %s\n", targetSubdirFiles.items[i]);
        }
    }
    for (int i = 0; i < targetRootFiles.count; i++) {
        int len = snprintf(NULL, 0, "%s" DIR_SEP_STR "%s", exeDir, targetRootFiles.items[i]);
        char *absPath = malloc(len + 1);
        if (absPath) {
            snprintf(absPath, len + 1, "%s" DIR_SEP_STR "%s", exeDir, targetRootFiles.items[i]);
            DumpFileContent(out, targetRootFiles.items[i], absPath);
            free(absPath);
        } else {
            fprintf(stderr, "Memory allocation failed for path, skipping file: %s\n", targetRootFiles.items[i]);
        }
    }

    fclose(out);
    printf("Output written to: %s\n", outputPath);

    free(outputPath);
    FreeStringList(&ignores);
    FreeStringList(&dirsWithFiles);
    FreeStringList(&rootFiles);
    FreeStringList(&subdirFiles);
    FreeStringList(&targetSubdirFiles);
    FreeStringList(&targetRootFiles);

    return 0;
}