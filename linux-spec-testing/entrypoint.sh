#!/bin/sh

# Set the MALLOC_TRACE environment variable
export MALLOC_TRACE=/usr/src/gnu-linux-tests/trace_debug.out
# export LD_PRELOAD=/usr/lib/debug/libc_malloc_debug.so

# Create the trace_debug file with the correct permissions
touch $MALLOC_TRACE
chmod 666 $MALLOC_TRACE

# Run the compiled program
./trace-malloc-1

# Run mtrace on the trace_debug file
mtrace ./trace-malloc-1 $MALLOC_TRACE

# Output the mtrace report
# cat $MALLOC_TRACE
