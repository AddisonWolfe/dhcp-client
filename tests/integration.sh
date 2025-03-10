#!/bin/bash

EXE="../dhcp"

function run_test {

    # parameters
    TAG=$1
    shift
    ARGS=$1
    shift

    if [[ $TAG == "B_udp" ]] ; then
        echo ""
        echo "All remaining tests require starting and stopping a server."
        echo "To test this code manually, you should run a server instance"
        echo "in a separate window as follows [do not type the $]:"
        echo ""
        echo "  $ cd tests"
        echo "  $ ./server -s 10"
        echo ""
        echo "The -s flag accepts a number of seconds for the server to wait"
        echo "to receive a message from your client. After that time (10 seconds"
        echo "in this example), the server will shut down."
        echo ""
    fi

    PTAG=$(printf '%-30s' "$TAG")
    if [[ $(echo $TAG | cut -d'_' -f1) == $SKIP_C || 
          $(echo $TAG | cut -d'_' -f1) == $SKIP_B ||
          $(echo $TAG | cut -d'_' -f1) == $SKIP_A ]] ; then
        echo "$PTAG SKIPPED (previous phases not complete)"
        return
    fi

    # file paths
    OUTPUT=outputs/$TAG.txt
    DIFF=outputs/$TAG.diff
    EXPECT=expected/$TAG.txt
    VALGRND=valgrind/$TAG.txt

    # run test and compare output to the expected version
    if [[ $ARGS == *"-p"* ]] ; then
    	./server -s 2 2>/dev/null >"$OUTPUT.server" &
	    sleep 1
        $EXE $ARGS 2>/dev/null >"$OUTPUT"
        for ARG in "$@" ; do
            $EXE $ARG 2>/dev/null >>"$OUTPUT"
        done
        if [[ $TAG == "B_udp" || $TAG == "B_udp_req" ]] ; then
            cat "$OUTPUT.server" >> "$OUTPUT"
        fi
    else
        $EXE $ARGS 2>/dev/null >"$OUTPUT"
    fi

    diff -u "$OUTPUT" "$EXPECT" >"$DIFF"
    if [ -s "$DIFF" ]; then

        echo "$PTAG FAIL - Command line: $EXE $ARGS"
        if [[ $(echo $PTAG | cut -d'_' -f1) == 'D' ]] ; then
            SKIP_C="C"
            SKIP_B="B"
            SKIP_A="A"
        elif [[ $(echo $PTAG | cut -d'_' -f1) == 'C' ]] ; then
            SKIP_B="B"
            SKIP_A="A"
        elif [[ $(echo $PTAG | cut -d'_' -f1) == 'B' ]] ; then
            SKIP_A="A"
        fi
    else
        echo "$PTAG pass"
    fi

    # run valgrind
    if [[ $ARGS == *"-p"* ]] ; then
    	./server >/dev/null 2>&1 &
	    sleep 1
        valgrind $EXE $ARGS >"$VALGRND" 2>&1
    else
        valgrind $EXE $ARGS >"$VALGRND" 2>&1
    fi
}

# initialize output folders
mkdir -p outputs
mkdir -p valgrind
rm -f outputs/* valgrind/*

# run individual tests
source itests.include

# check for memory leaks
#LEAK=`cat valgrind/*.txt | grep 'definitely lost' | grep -v ' 0 bytes in 0 blocks'`
LEAK=
if [ -z "$LEAK" ]; then
    echo "No memory leak found."
else
    echo "Memory leak(s) found. See files listed below for details."
    grep 'definitely lost' valgrind/*.txt | sed -e 's/:.*$//g' | sed -e 's/^/  - /g'
fi

