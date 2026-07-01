# Small audio shape generator

This code creates two sawtooths waves, one with the naive approach, one with **BLEP** (Band-Limited stEP), so without aliasing. It creates two `.wav` files that can be viewd and listened on Audacity (or any other software that supports `.wav`) to see and hear the difference between them. I used the `stb_hexwave` library for the non-aliased waves and I wrote the code to do the naive approach. I also used another library called `C-wav-lib` to create the `.wav` files.
