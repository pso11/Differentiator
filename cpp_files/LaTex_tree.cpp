#include <stdio.h>
#include <stdlib.h>

#include "main.h"
#include "LaTex_tree.h"
#include "error_codes.h"

extern size_t run_number;
extern size_t MAX_PATH_LEN;

diff_error_t fprintf_tex(void)
{
    diff_error_t error_status = OK;

    char* project_dir_path = define_tex_file(run_number);
    char tex_name[MAX_PATH_LEN] = {};
    snprintf(tex_name, sizeof(tex_name), "tex_%lld.png", dump_num);

    FILE* file = fopen(tex_name, "a+");
    if (file == NULL)
        return CANNOT_OPEN_FILE;

    if (no_or_empty_file_created(tex_name))
        fwrite_tex_intro(file);


    fclose(file);

    return error_status;
}

char* define_tex_file(size_t run_number)
{
    char* project_dir_path = (char*)calloc(MAX_PATH_LEN, sizeof(char));
    _getcwd(project_dir_path, MAX_PATH_LEN);

    char tex_dir_path[MAX_PATH_LEN] = {};
    sprintf(tex_dir_path, "%s\\LaTex", project_dir_path);

    _mkdir(tex_dir_path);
    _chdir(tex_dir_path);

    return project_dir_path;
}

diff_error_t fwrite_tex_intro(const char* file_name)
{
    diff_error_t error_status = OK;

    FILE* file = fopen("file_name", "a+");
    if (file == NULL)
        return CANNOT_OPEN_FILE;

    fprintf(file, "\\documentclass{article}\n"
                   "\\usepackage[utf8]{inputenc}\n"
                   "\\usepackage[russian]{babel}\n\n"
                   "\\begin{document}");
    fprintf(file, "И так, сегодня мы будем решать, считать и вообще насиловать введённое вами выражение: \n");

    return error_status;
}
