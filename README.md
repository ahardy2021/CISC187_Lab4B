# JUSTIFICATION
There is a major issue with determining which sort type is "fastest" in this code.
That issue is: we do not necessarily know how fast CPU -> L1 cache write speed is.

Yes, that is the main determining factor in figuring out how fast each algorithm is going to be.
Insertion sort is HEAVILY reliant upon write operations, and tries to use them to avoid doing read operations.
In situations where the array is already mostly sorted, this is great! 
However, knowing how to tell when the array is sorted is a major problem.

I decided to implement this while ONLY relying on neighbor comparison. Items near the back, if out of order,
will technically require the same number of reads/writes as an element near the front that is out of order.
However, the number of read/writes for a single element out of place near the front is more clearly
amortizable to O(1) time, so I focused on disorder near the back.

Essentially, I take a measure of the "anti-sortedness" of an array
in `SORT_INFO sort_choose(T arr[], long long len) @ sort.cpp`.

Positive numbers represent higher "anti-sortedness". The usage of "anti-sortedness" is important here,
since an array can have low overall entropy while being adversarialy designed (namely, being reverse-sorted).
Negative numbers represent higher "sortedness".
This nicely lines up with the idea that arrays with high entropy should tend towards **zero** (not lower) "sortedness".

If an array is more "sorted", that means it's closer to the best case for insertion sort than the worst case.
In that case, we choose insertion sort, as its lower total operations should be beneficial.
Otherwise, we choose selection sort, as it's lower usage of read operations becomes less relevant,
and is offset by insertion sort's higher operations.

To be quite honest, the time difference outside of best-case sorting doesn't matter, so always choosing insertion
sort could be beneficial in its own right, since you don't need to worry about spending time determining
which one is faster. Big-O fights Big-O, and nobody wins in the end.
