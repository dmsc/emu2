
// DOS file names to Unix file names conversions

#ifndef DOSNAMES_H
#define DOSNAMES_H

#include <stdint.h>

// Flags for dos_unix_path
#define DOS_PATH_EXIST 0 // File must exist
#define DOS_PATH_FORCE 1 // Return lowercase path if file does not exist
#define DOS_PATH_TRUNC 2 // Fall back to 8.3 truncation for existing 8.3 files

// Converts a DOS full path to equivalent Unix filename
// If the file exists, returns the name of the file.
// If the file does not exist and DOS_PATH_FORCE is set, returns the possible lowercase
// name.
// If the file does not exist and DOS_PATH_FORCE is not set, returns null, but if append
// is not null the search is retried searching inside the append paths.
// If DOS_PATH_TRUNC is set (without DOS_PATH_FORCE), over-length components fall back to
// matching existing genuine 8.3 entries.
char *dos_unix_path(int addr, int flags, const char *append);

// Converts a DOS FCB file name to equivalent Unix filename
// If the file exists, returns the name of the file.
// If the file does not exists, and "force" is true, returns the possible lowercase name.
// If the file does not exists, and "force" is false, returns null, but if append is not
// null the search is retried searching inside the append paths.
char *dos_unix_path_fcb(int addr, int force, const char *append);

// Changes current working directory
int dos_change_cwd(char *path);
int dos_change_dir(int addr);

// Returns a DOS path representing given Unix path in drive
char *dos_real_path(const char *unix_path);

// Gets current working directory
const uint8_t *dos_get_cwd(int drive);

// Sets/gets default drive
void dos_set_default_drive(int drive);
int dos_get_default_drive(void);

// Struct used as return to dosFindFirstFile
struct dos_file_list
{
    uint8_t dosname[13];
    char *unixname;
};

// Implements "find first file" and "next file" DOS functions.
// Returns a list with filenames compatibles with the DOS filespec, as pairs
// The list will be deleted at the next call
struct dos_file_list *dos_find_first_file(int addr, int label, int dirs);
struct dos_file_list *dos_find_first_file_fcb(int addr, int label);

// Frees a fileList.
void dos_free_file_list(struct dos_file_list *dl);

// Normalizes DOS path, removing relative items and adding base
// Modifies the passed string and returns the drive as integer.
int dos_path_normalize(char *path, unsigned max);
#endif // DOSNAMES_H
