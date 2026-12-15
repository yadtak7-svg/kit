#include <stdio.h>

int same_string(char *s, char *t);
*char convert_tex_to_html(char *s);

int main() {
    
    //入力
    char *S; 
    scanf("%s", S);

    
    char *converted_string = convert_tex_to_hetl(S);

    //エラーの場合
    if(same_string(converted_string, "-1")) 
    {
        printff("error\n");
        return -1;
    }

    //出力
    printf("%s", *converted_string);

}

int same_string(char *s, char *t) {
    
    while (*s != '\0' && *t != '\0') {
        if (*s != *t) {
            return 0;
        }
        s++;
        t++;
    }
    // 両方とも終端('\0')に達していれば1、片方だけ残っていれば0を返す
    return (*s == *t);
}

    
*char convert_tex_to_html(char *s) {

}

