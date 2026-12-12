_This project has been created as part of the 42 curriculum by gipaglie_

# Description

# Instructions

# Blocking case handled
section describing all the concurrency issues ad-
dressed in your solution (e.g., deadlock prevention and Coffman’s conditions, star-
vation prevention, cooldown handling, precise burnout detection, and log serializa-
tion).

# Thread synchronization mechanisms
section explaining the specific thread-
ing primitives used in your implementation (pthread_mutex_t, pthread_cond_t,
custom event implementation) and how they coordinate access to shared resources
(dongles, logging, monitor state). Include examples of how race conditions are
prevented and how thread-safe communication is achieved between coders and the
monitor.


# Resources
- "[Operative Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/)" written by Remzi H. Arpaci-Dusseau and Andrea C. Arpaci-Dusseau (University of Wisconsin-Madison).
It's a free online operating systems book (CC license), centered around three conceptual pieces that are fundamental to operating systems: **virtualization**, **concurrency**, and **persistence**. 
- AI usage: the only AI used (LLMs, not coding agents) were Lumo by Proton and Duckai by Duckduckgo as they're gratis, don't require login and have good privacy policies. Lumo doesn't use prompts to train the local models it runs; Duckai is just an "anonymous" interface for Chatgpt, Claude and other models.
At LLMs were asked informations about concurrency and possible implementations of parts of the problem but they were never used directly to write the code.
