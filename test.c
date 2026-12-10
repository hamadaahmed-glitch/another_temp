#include <stdio.h>
#include <stdlib.h>

int ft_strlen(char const *s){
    int len = 0;
    while(s[len])
        len++;
    return (len);
}

char *ft_strdup(const char *s){
    char *dup;
    size_t len;
    size_t i;

    if(s == NULL)                                                                       
        return (NULL);
    len  = ft_strlen(s);
    dup = (char *)malloc(len + 1);
    if(!dup)
        return (NULL);
    i = 0;
    while(s[i])
        dup[i++] = s[i];
    dup[i] = 0;
    return (dup);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	s_len;
	size_t	i;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		return (ft_strdup(""));
	if (len > s_len - start)
		len = s_len - start;
	sub = (char *)malloc(sizeof(char) * (len + 1));
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len && s[start + i])
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

static size_t	count_words(char const *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	size_t	i;
	size_t	word_len;

	if (!s)
		return (NULL);
	result = (char **)malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (*s)
	{
		if (*s != c)
		{
			word_len = 0;
			while (s[word_len] && s[word_len] != c)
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
  
int main(){
    char *s = "hell o guys how is your day goin a a ala ";
    char **ss = (char **)ft_split(s, 32);
    while(*ss){
        printf("result : %s\n", *ss);
        (ss)++;
    }
}
