#include<stdio.h>
#include<string.h>
#include<ctype.h>

int is_letter(unsigned char c)
{
  return (isalpha(c) || c >= 128); //isalpha extended to include german characters like umlaute and ss
}

const char *hide_article(char *s)
{
  // we want to hide *one* article from the sentence, we'll do the first one, to keep things simple
  // (eliminating all loses too much information, makes it impossible to have a right answer)
  // " der " " die " " das " " den " " dem " " des "
  // "Der " "Die " "Das " "Den " Dem " "Des "
  static const char *articles[] = {"der", "die", "das", "den", "dem", "des"};
  char cut[4]="xxx";
  int cnt = 6, len = strlen(s);
  for(int i=0;i<len-2;i++) // i can read pairs of 3 from 0 to ... len - 2
  {

    if (i != 0 && is_letter(s[i - 1])) continue; // skip, there's a letter to the left, or line start
    if(is_letter(s[i+3])) continue; //skip, there's a letter to the right, or line ends
    
    for(int k = 0; k < 3; k++)
      cut[k]=tolower((unsigned char)s[i+k]);
    
    for(int j=0; j < cnt; j++)
      if(strncmp(cut, articles[j], 3) == 0)
      {
         memmove(s+i, "---", 3);
         return articles[j];
      }
  }
  return NULL;
}

void game_loop(FILE *f)
{
  char *p;
  int ch;
  char sentence[256], cloze[256]="", guess[16];
  const char *answer;
  printf("Fill in the following sentences with the missing article:\n");
  while(fgets(sentence, sizeof(sentence), f) != NULL)
  {
    p = strchr(sentence, '\n');
    if(p != NULL)
      *p='\0';
    strcpy(cloze, sentence);

    answer = hide_article(cloze);
    if(answer == NULL) continue;
    //we display a cloze, prompt the user to type what fits (we ignore capitalization)
    //we give feedback on the input, good or bad, then next cloze
    printf("%s\n> ", cloze); //prompt
    if(fgets(guess, sizeof(guess), stdin)==NULL) break;
    p = strchr(guess, '\n');
    if(p!=NULL)
      *p='\0';
    else while((ch=getchar())!='\n' && ch != EOF);

    //checking answer
    for(int i=0;i<3 && guess[i]!='\0';i++) guess[i]=tolower((unsigned char)guess[i]);
    if(strcmp(answer, guess)==0)
      printf("Good job!\n");
    else printf("Wrong! The answer should be <%s>!\n", answer);
    
  }
  printf("No more sentences left!\n");
}

void display_table(void)
{    
  puts("+=====================================================+");
  puts("|              GERMAN DEFINITE ARTICLES               |");
  puts("+------------+-----------+----------+--------+--------+");
  puts("| Case       | Masculine | Feminine | Neuter | Plural |");
  puts("+============+===========+==========+========+========+");
  puts("| Nominative | der       | die      | das    | die    |");
  puts("| Accusative | den       | die      | das    | die    |");
  puts("| Dative     | dem       | der      | dem    | den    |");
  puts("| Genitive   | des       | der      | des    | der    |");
  puts("+============+===========+==========+========+========+");
}

void display_help(void)
{  
  puts("Usage:");
  puts("  artikel -f <file>   Start the quiz with sentences from <file>");
  puts("  artikel -l          Display the German definite articles table");
  puts("  artikel -h          Show this help message");
}

void print_usage_error(void)
{
  fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details.\n");
}

int main(int argc, char *argv[])
{
  /*
  Intended usage: (* = WIP)
    * artikel -f PATH-TO-FILE (starts the game with the content of the file)
    * artikel -h (lists commands)
    * artikel -l (lists the definite article table for german)
  */

  /*
  THINGS TO GUARD AGAINST
    * bad files (that don't exist
  */

  //processing the argument(s)

  //do we have one argument?
  if(argc<2) { print_usage_error(); return 1; }
  // does the argument have the right form?
  if(argv[1][0]!='-' || argv[1][1] == '\0' || argv[1][2] != '\0') { print_usage_error(); return 1; }
  //Checking what argument was passed, if the argument number is good, and running a function for the desired result
  switch(argv[1][1])
  {
    case 'f':
    {
      if(argc!=3) { print_usage_error(); return 1; }
      FILE *f = fopen(argv[2], "r");
      if(f==NULL) { perror(argv[2]); return 1; }
      game_loop(f);
      fclose(f);
      break;
    }
    case 'l':
      if(argc!=2) { print_usage_error(); return 1; }
      display_table();
      break;
    case 'h':
      if(argc!=2) { print_usage_error(); return 1; }
      display_help();
      break;
    default:
      print_usage_error(); return 1;
  } 
  
  return 0;
}
