# 04 Scheduler

Start with round-robin scheduling.

Each timer tick increments kernel time. Once task stacks exist, the tick handler
can choose the next ready task and call the assembly context switch routine.
