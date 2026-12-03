#pragma once

// info.h :
//
// info about evre to be used by other files

//                 modified semver:
//                     X.Y.Z:ww
//
//         X : major version
//
//         Y : minor version
//
//         Z : patch
//
// w : feature implementation (0-padded to 2 digits)
//   |
//   | (i.e, if this is present then something is being
//   |   actively developed in the version being used)

#define EVRE_VERSION  "0.1.0:01"

#define EVRE_TITLE    "fern"
#define EVRE_SUBTITLE "indev - parser(s)"

#define AUTHOR_NAME   "kolibri"
#define AUTHOR_UNAME  "kroshibrie"
