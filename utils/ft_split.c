#include "push_swap.h"

char **ft_split(const char *s, char c){
    char **result;
    size_t i;
    size_t word_len;
    
    if(!s)
        return (NULL);
    result = (char **)malloc(sizeof(char *) * (count_words(s, c) + 1));
    if (!result)
        return (NULL);
    i = 0;
    while(*s)
    {
        if(*s != c)
        {
            word_len = 0;
            while(s[word_len] && s[word_len] != c)
                word_len++;
            result[i++] = ft_substr(s, 0, word_len);
            s += word_len;
        }
        else 
            s++;
    }
    result[i] = NULL;
    return (result);
}


