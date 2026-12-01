#!/bin/bash

#try using export ENV_VAR=gcc -E -x c - v | grep '^ /'
#or ENV_VAR=find /usr /lib /opt -type d -path "*/include/c++" -print -quit 2>/dev/null

#first install in a new terminal
if [[ "$LEMON" != "set" && "$INCDIR" == "" ]]; then
    export LEMON=set
    dir=$(find /usr /lib /opt -type d -path "*/include/c++" -print -quit 2>/dev/null)
    export INCDIR=$dir
    if [ "$INCDIR" ==  "" ]; then
	echo "Couldn't find /usr/include, install the second time using source ./install.sh"
    fi
elif [ "$LEMON" = "set" ]; then
    if [ "$#" != 1 ]; then
        echo "Usage: ./install all or ./install <filename>"
    else
        buf=$INCDIR
        end=$((${#buf}-4))
        dirc=${buf:0:$end}
        if [ "$1" = "all" ]; then
            cp ./include/* $dirc
            echo "Installed Successfully at $dirc"
        elif [ "$1" != "all" ]; then
            if [ -f "./include/$1" ]; then
                cp ./include/$1 $dirc
                echo "$1 Installed Successfully at $dirc"
            else
                echo "$1 does not exist"
            fi
        fi
    fi
fi
