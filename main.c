#include<stdio.h>

void game_loop(FILE *f)
{
  //...
  }
void display_table(void);
void display_help(void);

void throw_usage_error(void)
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
    * bad files (that don't exist, that don't have articles)
  */

  //processing the argument(s)

  //do we have one argument?
  if(argc<2) { throw_usage_error(); return 1; }
  // does the argument have the right form?
  if(argv[1][0]!='-' || argv[1][1] == '\0' || argv[1][2] != '\0') { throw_usage_error(); return 1; }
  //Checking what argument was passed, if the argument number is good, and running a function for the desired result
  switch(argv[1][1])
  {
    case 'f':
      if(argc!=3) { throw_usage_error(); return 1; }
      FILE *f = fopen(argv[2], "r");
      if(f==NULL) { fprintf(stderr, "File error!"); return 1; }
      game_loop(f);
      fclose(f);
      break;
    case 'l':
      if(argc!=2) { throw_usage_error(); return 1; }
      display_table();
      break;
    case 'h':
      if(argc!=2) { throw_usage_error(); return 1; }
      display_help();
      break;
    default:
      throw_usage_error(); return 1;
  } 
  
  return 0;
}
