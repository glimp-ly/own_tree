#include <stdio.h>
#include <dirent.h>
#include <string.h>

void print_file(const char *name, int is_dir, int indent){
    if (indent)
        printf("%*c", indent * 2, ' ');
    if (is_dir)
        printf("\033[1;32m%s\033[0m\n", name);
    else
        printf("%s\n", name);
}

int walk(const char *path, int indent, int hidden) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return 1;
    }

    struct dirent *dp;
    while((dp = readdir(dir)) != NULL) {
        const char *name = dp->d_name;

        // ignore files
        if (strcmp(name, ".") == 0 || strcmp(name,"..") == 0 || (hidden && name[0] == '.')){
            continue;
        }

        if (dp->d_type == DT_DIR) {
            print_file(name, 1, indent);

            // walk to subdir
            size_t len = strlen(path) + strlen(name) + 2;
            char subdir[len];
            snprintf(subdir, len, "%s/%s", path, name);

            walk(subdir, indent+1, hidden);
        }else {
            print_file(name, 0, indent);
        }
    }

    closedir(dir);
    return 0;
}

int main(int argc, char **argv){
    const char *path = "."; // default path is current dir
    int hidden = 1;

    if (argc > 3){
        printf("Error\nUsage: <command> <path> < -sh or --show_hidden >\nUsage: <command>\n");
        return 1;
    }

    if (argc > 1) {
        if (argv[1][0] != '-') {
            path = argv[1];
        } else if (strcmp(argv[1],"-sh") == 0 || strcmp(argv[1], "--show_hidden") == 0) {
            hidden = 0;
        } else {
            printf("Error\nUsage: <command> <path> < -sh or --show_hidden >\nUsage: <command>\n");
            return 1;
        }
    }

    if (argc > 2) {
        if (strcmp(argv[2],"-sh") == 0 || strcmp(argv[2], "--show_hidden") == 0) {
            hidden = 0;
        } else {
            printf("Error\nUsage: <command> <path> < -sh or --show_hidden >\nUsage: <command>\n");
            return 1;
        }

    }

    int err = walk(path, 0, hidden);

    return err;
}
