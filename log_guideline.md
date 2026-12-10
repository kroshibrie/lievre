# guideline for cli output
this is mostly just to remind myself when to use what type of output

- if it's regarding the user (i.e, --help, warnings IN THE USER'S CODE, errors IN THE USER'S CODE):
use pretty formatted output

- if it's a diagnostic for what the compiler is doing step by step:
use log.h infos and debugs and stuff ( to be hidden at release )

- if it's a consequence of an internal compiler error:
use log.h error/warning/fatal
