#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LINE_MAX 100
#define DELIM "," // CSV delimiter

char *ifile, *ofile;
unsigned filter_age_max;
FILE *istream, *ostream;

#define USAGE                                                                  \
  "Filters CSV rows, keeping only those with provided maximum age\n"           \
  "%s max-age [input-file] [output-file]\n\n"                                  \
  "Example:\n"                                                                 \
  "%s max-age input.csv output.csv\n"                                          \
  "%s max-age input.csv (output to stdout)\n"                                  \
  "%s max-age           (input from stdin, output to stdout)"

void filter_stream(FILE *istream, FILE *ostream) {
  char line[LINE_MAX];
  char *fgets_return;
  char *name, *age_str;
  size_t line_no = 0;

  while (!feof(istream)) {
    ++line_no;

    // Read a line from `istream` and assign the return value to `fgets_return`
    // my code start
    // læser den første linje i istream ind i *line*. og gør det op til
    // *LINEMAX*. og sætter *fgets_return* lig med *line*
    fgets_return = fgets(line, LINE_MAX, istream);
    // my code end

    if (fgets_return && *fgets_return != '\n') {
      if (strlen(line) > 1) {
        // Assign `name` and `age_str` using `strtok`
        // my code
        // sscanf(line, "%s", age_str);

        // fidner det første "sektion" definderet ud fra *Delim* og til skriver
        // den til *name*
        name = strtok(line, DELIM);

        // fidner den anden  "sektion" definderet ud fra *Delim* og til skriver
        // den til *age_str*
        age_str = strtok(NULL, "\n");

        // Alternative to strtok:
        // sscanf(line, "%*[^,],%d", &age);

        if (!age_str) {
          // Error message
          // my code
          printf("no age found on line: %zu\n", line_no);
          // my code end
          continue;
        }
      }
    } else {
      // Error message
      // my code
      printf("no info found on line: %zu\n", line_no);
      // my code end
      continue;
    }

    // Age processing
    unsigned age;
    auto recognized_count = sscanf(age_str, "%d", &age);
    if (recognized_count == 1) {
      if (age <= filter_age_max) {
        // Forward input line to `ostream`
        // my code
        // printer *name* *age* i *ostream* filen
        fprintf(ostream, "%s, %d \n", name, age);
        // my code end
      }
    } else {
      // Error message
      // my code
      printf("age on line %zu is above max age\n", line_no);
      // my code end
    }
  }
}

int main(int argc, char *argv[]) {
  switch (argc) {
  case 4:
    // max-age ifile ofile
    ofile = argv[3];
  case 3:
    // max-age ifile
    ifile = argv[2];
  case 2:
    // max-age
    if (!sscanf(argv[1], "%d", &filter_age_max)) {
      puts("First argument is not an age.\n");
      exit(EXIT_FAILURE);
    }
    break;
  default:
    printf(USAGE, argv[0], argv[0], argv[0], argv[0]);
    return EXIT_SUCCESS;
  }

  if (ifile) {
    // Open `ifile` and assign it to `istream`
    // my code
    istream = fopen("name.csv", "r");
    // my code end
  } else {
    // Set `istream` if no file provided
    // my code
    istream = stdin;
    // my code end
  }

  if (ofile) {
    // Open `ofile` and assign it to `ostream`
    // my code
    // fortæller at vi skal readigere i filen *ofile*
    ostream = fopen(ofile, "a");

    // Exit program with an error message if file cannot be opened
    if (ostream == NULL) {
      printf("no file with the name %s could be found\n", ofile);
      exit(EXIT_FAILURE);
    }
  } else {
    // Set `ostream` if no file provided

    // my code
    ostream = stdout;
    // my code end
  }

  filter_stream(istream, ostream);
  // my code
  // lukker de to filer vi har arbejdet med
  fclose(istream);
  fclose(ostream);
  // my code end
}