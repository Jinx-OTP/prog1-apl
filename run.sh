#!/bin/bash

main_file="src/main.c"
flags=""
includes=""

for argument in "$@"
do
    if [ "$argument" = "test" ]
    then
        flags="${flags} -DTEST"
        includes="${includes} src/tests/*.c"
    else
        flags="${flags} ${argument}"
    fi

done


includes="${includes} src/models/*.c src/data-access/*.c src/ui/*.c src/ui/*/*.c"

if $(gcc $main_file $includes $flags -o tt-league) 
then
    ./tt-league
fi
