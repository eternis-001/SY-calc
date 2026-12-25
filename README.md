This is a simple CLI calculator made in C using the shunting yard algorithm by making an RPN(reveresed polished notation) expression

# The code is highly unsafe with bad error handling currently, DO NOT USE


# Usage :

```sh
git clone https://github.com/eternis-001/SY-calc.git
cd SY-calc
make main
```

The make just makes a linux executable

After that simply do this in your terminal `./calc -CLI`

The calculator supports unary values, PEMDAS, and most math operators outside of ^, %, and root operators, The calcualtions are actually done in a single function called do_math, which takes an string and returns the answer

Which is a decision meant to help with my other studies
 

I avoided usage of LLMS as this was a learning project
