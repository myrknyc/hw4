#include "hw6.h"
int validCommand(int argc, char const *argv[]);
void simpleSearchandReplace();
void wildCard();
int isalp(char c);
/**
 * Process your command line arguments here!
 */

char *searchText = NULL;
char *replaceText =NULL;
char *inputFileName = NULL;
char *outputFileName = NULL;
char *line = NULL;
char *res = NULL;
int wildcard = 0;
char *suffix = NULL;
char *prefix = NULL;    
int start = 0;
int end = 0;
int lCount =0, wCount = 0;

int isalp(char c)
{
    if(c >= 'a' && c <= 'z')
    {
        return 1;
    }
    else if(c >= 'A' && c <= 'Z')
    {
        return 1;
    }
    else if(c >= '0' && c <= '9')
    {
        return 1;
    }

    return 0;
}

int validCommand(int argc, char const *argv[])
{
    int sCount=0;
    int rCount=0;

    if(argc<7)
    {
        return MISSING_ARGUMENT;
    }
    for(int i=1; i<argc -2; i++)
    {
        if(strcmp(*(argv+i), "-s")==0)
        {
            sCount++; i++;

            if(i>=argc-2 || argv[i][0] == '-')
            {
                searchText=NULL;
            }
            else
            {
                searchText = *(argv+i);
            }
        }
        if(strcmp(*(argv+i), "-r")==0)
        {
            rCount++; i++;
            if(i>=argc-2 || argv[i][0] == '-')
            {
                replaceText=NULL;
            }
            else
            {
                replaceText = *(argv+i);
            }

        }
        if(strcmp(*(argv+i), "-l")==0)
        {
            lCount++; i++;
            if(i>=argc-2 || argv[i][0] == '-')
            {
                line=NULL;
            }
            else
            {
                line = *(argv+i);
            }
        }
        if(strcmp(*(argv+i), "-w")==0)
        {
            wCount++;
        }
    }

    if(sCount>1 || rCount>1 || lCount>1 || wCount>1)
    {
        return DUPLICATED_ARGUMENTS;
    }

    inputFileName = argv[argc-2];
    outputFileName =  argv[argc-1];
    FILE *input = fopen(inputFileName, "r");
    FILE *output = fopen(outputFileName, "w");

    if(input == NULL)
    {
        return INPUT_FILE_MISSING;
    }
    if(output == NULL)
    {   
        fclose(input);
        return OUTPUT_FILE_UNWRITABLE;
    }

    if(sCount!=1 || searchText==NULL)
    {
        fclose(input);
        fclose(output);
        return S_ARGUMENT_MISSING;
    }
    if(rCount!=1 || replaceText == NULL)
    {
        fclose(input);
        fclose(output);
        return R_ARGUMENT_MISSING;
    }

    if(lCount==1)
    {
        if(line==NULL)
        {
            fclose(input);
            fclose(output);
            return L_ARGUMENT_INVALID;
        }

        start = strtol(line, &res, 10);
        if(res==line)
        {
            fclose(input);
            fclose(output);
            return L_ARGUMENT_INVALID;
        }
        if(*res != ',')
        {
            fclose(input);
            fclose(output);
            return L_ARGUMENT_INVALID;
        }
        char *sec = res +1;
        end = strtol(sec, &res, 10);
        if(res==sec)
        {
            fclose(input);
            fclose(output);
            return L_ARGUMENT_INVALID;
        }
        if(start<1 || end <1 || start>end)
        {
            fclose(input);
            fclose(output);
            return L_ARGUMENT_INVALID;
        }
    }

    char *star =strchr(searchText, '*');

    if(wCount==1)
    {
        if(star==NULL)
        {
            fclose(input);
            fclose(output);
            return WILDCARD_INVALID;
        }
        else if(strchr(star+1, '*')!=NULL)
        {
            fclose(input);
            fclose(output);
            return WILDCARD_INVALID;
        }
        else if(star==searchText)
        {
            suffix = star +1;
            if(*(suffix)==0)
            {
                fclose(input);
                fclose(output);
                return WILDCARD_INVALID;
            }
            
            for(int i = 0; suffix[i]!=0; i++)
            {
                if(!isalp(suffix[i]))
                {
                    fclose(input);
                    fclose(output);
                    return WILDCARD_INVALID;
                }
            }
        }
        else if(*(star+1)==0)
        {
            int prefixL = star-searchText;
            if(prefixL == 0)
            {
                fclose(input);
                fclose(output);
                return WILDCARD_INVALID;
            }
            for(int i=0; i<prefixL; i++)
            {
                if(!isalp(searchText[i]))
                {
                    fclose(input);
                    fclose(output);
                    return WILDCARD_INVALID;
                }
            }
            prefix =searchText;
        }
        else
        {
            fclose(input);
            fclose(output);
            return WILDCARD_INVALID;  
        }
    }
    
    fclose(input);
    fclose(output);

    return 0;
}

void simpleSearchandReplace()
{
    FILE *input = fopen(inputFileName, "r");
    FILE *output = fopen(outputFileName, "w");

    if(input==NULL || output==NULL)
    {
        return ;
    }
    
    char buffer[1000];
    buffer[0] = 0;
    int currentLine = 1;

    while(fgets(buffer, sizeof(buffer),input)!=NULL)
    {
        int process = 0;
        if(lCount==0)
        {
            process=1;
        }
        else if(currentLine>=start && currentLine <=end)
        {
            process =1;
        }

        if(process)
        {
            if(wCount==0)
            {
                char result[1000];
                result[0] = 0;

                char *current = buffer;
                char *found = NULL;

                while((found=strstr(current, searchText))!=NULL)
                {
                    strncat(result, current, found-current);
                    strcat(result, replaceText);
                    current = found + strlen(searchText);
                }
                
                strcat(result, current);
                fputs(result, output);
            }
            else
            {
                wildCard(buffer, output);
            }
        }
        else
        {
            fputs(buffer, output);
        }
        currentLine++;
    }
}

void wildCard(char *buffer, FILE *output)
{
    char result[1000];
    result[0] = '\0';
    int i=0;
    if(suffix)
    {
        
        while(buffer[i]!=0)
        {
            int isWordStart = (i==0) || isspace(buffer[i-1]) || ispunct(buffer[i-1]);
            if(isWordStart && isalp(buffer[i]))
            {
                int m = 0;
                int wordStart = i;

                while(buffer[i]!=0 && isalp(buffer[i]))
                {
                    i++;
                }
                int wordEnd = i;

                int wordLen = wordEnd-wordStart;
                int suffixLen = strlen(suffix);

                if(wordLen>= suffixLen)
                {
                    m=1;
                    for(int j=0; j<suffixLen; j++)
                    {
                        if(buffer[wordEnd-suffixLen+j]!=suffix[j])
                        {
                            m=0;
                            break;
                        }
                    }
                }

                if(m)
                {
                    strcat(result, replaceText);
                }
                else
                {
                    strncat(result, &buffer[wordStart], wordLen);
                }
            }
            else
            {
                strncat(result, &buffer[i], 1);
                i++;
            }

        }
    }
    else if(prefix)
    {
        char *star = strchr(prefix, '*');
        int prefixLen = star-prefix;

        while(buffer[i]!=0)
        {
            int isWordStart = (i==0) || isspace(buffer[i-1]) || ispunct(buffer[i-1]);

            if(isWordStart && isalp(buffer[i]))
            {
                int m =0;
                int wordStart =i;

                while(buffer[i]!=0 && isalp(buffer[i]))
                {
                    i++;
                }
                
                int wordEnd = i;
                int wordLen = wordEnd-wordStart;

                if(wordLen>=prefixLen)
                {
                    m=1;
                    for(int j=0; j<prefixLen; j++)
                    {
                        if(buffer[wordStart+j]!=prefix[j])
                        {
                            m=0;
                            break;
                        }
                    }
                }

                if(m)
                {
                    strcat(result, replaceText);
                }
                else
                {
                    strncat(result, &buffer[wordStart], wordLen);
                }
            }
            else
            {
                strncat(result, &buffer[i], 1);
                i++;
            }
        }
    }
    else
    {
        return;
    }
    fputs(result, output);
}   

int main(int argc, char const *argv[])
{   

    int result = validCommand(argc, argv);
    if(result!=0)
    {
        return result;
    }
    simpleSearchandReplace();
    return 0;
}


/**
 * It is recommended that you create helper functions to help create this program. 
 * However, remember to write ALL your code inside of hw6.c and don't modify the header files.
 */