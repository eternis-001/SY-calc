## This is a simple CLI calculator made in C using the shunting yard algorithm by making an RPN(reveresed polished notation) expression

### The code is highly unsafe with bad error handling currently, DO NOT USE


# Usage :

```sh
git clone https://github.com/eternis-001/SY-calc.git
cd SY-calc
make main
```

The make just makes a linux executable

After that simply do this in your terminal `./calc -CLI`

You can also do `make clean` in your terminal to get rid of calc

The calculator supports unary values and PEMDAs using shunting yard

the calculator supports the following operators for now

` + - / * `

support for ^ will be added on a later due.

unary value are checked when they are being tokenized, a single if statement checks for double operators or a opening parenthesis before assigning the vales

before above approach i used a function called sign_fixer which would work by changing the value of an operand based on given sign and shift every element in the array to the right once, which was O(n^2), current method is O(1)

I voided usage of LLMS as this was a learning project
