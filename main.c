#include<stdio.h>

void game_loop(FILE *f);
void display_table();
void display_help();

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

  // do they all start with '-'?
  for(int i = 1; i < argc; i++)
  {
    if(argv[i][0]!='-') { fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details."); return 1; }
  }
  
  //Checking if the arguments passed are all good, if yes, we run a function for the desired result
  switch(argv[1][1])
  {
    case 'f':
      if(argc!=3) { fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details."); return 1; }
      FILE *f = fopen(argv[2], "rt");
      if(f==NULL) { fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details."); return 1; }
      game_loop(f);
      break;
    case 'l':
      if(argc!=2) { fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details."); return 1; }
      display_table();
      break;
    case 'h':
      if(argc!=2) { fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details."); return 1; }
      display_help();
      break;
    default:
      fprintf(stderr, "Invalid usage! Use 'artikel -h' for usage details."); return 1;
      break; 
  } 
  
  return 0;
}
