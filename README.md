# Linux Perf & Flame Graphs

This repository contains a script ``main.cpp`` written in C++.
This script contain a simple implementation of matrix multiplication.

It is designed to be easily configured for performance profiling using Linux's `perf` tool and visualized with Flame Graphs.

## Program controlling variables

As previously stated, this program implements a simple matrix multiplication algorithm.
The size of the matrices can be controlled by changing the `N` variable in the code as of now the matrices will always be squares.
The matrices are initialized with semi random values as the seed for the random number generator is fixed.

There are two other group of variables that determine what the program does.

### Validation and output control

The first group of variables controls if the program validates the result of the multiplication and if it stores the result of the multiplication in a file.
      
* `verify`: if set to `true`, the program will try to validate the result of the multiplication by comparing it to a matrix saved in a file.
* `store`: if set to `true`, the program will store the result of the multiplication in a file.
  * Be mindful of the size of the matrices, the numbers in them and the algorithm used to generate this matrix


### Algorithm control

The second group of variables controls the algorithm used to perform the multiplication.
Only one of these logical variables should be set to `true` at a time.

* ``doSimple``: if set to `true`, the program will use a simple triple nested loop algorithm to perform the multiplication.
* ``doSum``: if set to `true`, the program will use a triple nested loop algorithm with an local helper variable as to lower the amount of reads needed for the multiplication.
* ``doParallel``: if set to `true`, the program will use a parallelized version of the simple triple nested loop algorithm using OpenMP.
                     

## C++ compilation
                          
As with any C++ program, you can compile it using `g++` with different optimization levels.
These are configured using the `-O` (big O) flag.
Because this implementation contains a parallelized section using OpenMP, you should also include the `-fopenmp` flag.

You should also include the `-fno-omit-frame-pointer` flag as it tells the compiler to keep the frame pointer register in generated code. This is important for accurate stack traces, as it makes it easier to unwind the call stack.

The `-g` flag tells the compiler to include debug information in the generated binary.

```bash
 # Compile with optimization level O2
 g++ -fopenmp -O2 -g -fno-omit-frame-pointer main.cpp -o multiply 
```

## Running the program with `perf`
                               
[PerfWiki](https://perfwiki.github.io/main/) is a great resource to learn more about `perf` and its capabilities.
``man`` on linux is also a great resource to learn more about `perf` and its capabilities or you can type ``perf --help`` in your terminal to view the program help. 
Ths also works with ``perf record --help``, ``perf report --help`` and so on.


### Recording performance data

To record the performance data using `perf`, you can use the following command ``perf record`` with the following flags:
* ``-F %d``: This sets the sampling frequency to ``%d`` Hz, meaning that `perf` will take a sample approximately every 10 milliseconds if you set ``-F 99``,  which is the recommended starting setting. This frequency is a balance between capturing enough data to analyze performance and not overwhelming the system with too many samples.
* ``-g``: Enables call-graph (stack chain/backtrace) recording for both kernel space and user space.
* ``-e cashe-misses,cycles,instructions``: This specifies the events to be recorded.  


```bash
 perf record -F 99 -g ./multiply
```

This wil generate a file named `perf.data` in the current directory with all the captured data from the run of the script.

### Program run analysis

You can use ``perf stat`` for a summary of statistics about the performance of a program, such as the number of instructions executed, CPU cycles, cache misses, and other hardware events. 

You can also use ``-d`` flag for more detailed reporting.

```bash
 perf stat -d ./multiply
```

### Other functions or perf

For example:                           
* ``perf list``: Lists all the available performance events that can be monitored on the system.
* ``perf top``: Displays a real-time view of the most CPU-intensive functions and processes
* ``perf report``: Analyzes and displays the data collected by `perf record`, providing insights into where time was spent during the execution of a program.
* ``perf annotate``: Provides a detailed view of the assembly code for functions, annotated with performance data to help identify hotspots in the code.



## Generating Flame Graphs

Flame graphs were created by Brendan Gregg and he created a official [documentation](https://www.brendangregg.com/flamegraphs.html).


As Flame Graphs are a tool for visualization of stack traces, 
that can be generated from multiple different sources, 
we will need to convert the `perf` data into a format that can be used to generate Flame Graphs.

I will take the liberty to assume that you have already cloned the Flame Graphs repository into a subdirectory and you have all of the prerequisites for running them.
                                                        
If not, run:
```bash
 git clone https://github.com/brendangregg/FlameGraph.git
```

Generating Flame Graphs from `perf` data is a multi-step process.
1. Use `perf script` to convert the `perf.data` file into a human-readable format.
   This command will output the stack traces and other performance data collected during the program execution.

   ```bash
   perf script > out.perf
   ```
   
2. Use the `stackcollapse-perf.pl` script from the Flame Graphs repository to collapse the stack traces into a format suitable for generating Flame Graphs.

   ```bash
   ./FlameGraph/stackcollapse-perf.pl out.perf > out.folded
    ```
 
3. Finally, use the `flamegraph.pl` script to generate the Flame Graph SVG file from the collapsed stack traces.
   * You can customize the appearance of the Flame Graph using various options provided by the `flamegraph.pl` script.

   ```bash 
   ./FlameGraph/flamegraph.pl out.folded > flamegraph.svg
   ```                  
   
Or you can do it using pipes in one command:
```bash
 perf script | ./FlameGraph/stackcollapse-perf.pl | ./FlameGraph/flamegraph.pl > flamegraph.svg
```
This will generate a file named `flamegraph.svg` in the current directory, which you can open in a web browser to visualize the performance data.
   
