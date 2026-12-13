"""Replay the majority strategies and their alternating best responses.

Python 3.10 or newer. All scores are exact counts out of 4**n inputs.
Enumerating answers in standard integer order breaks ties deterministically.
"""

from math import comb


def initial_alice(n):
    """Pack x into the low m bits, a above x, then the optional final bit."""
    m = n // 2
    mask = (1 << m) - 1
    answers = []
    for word in range(1 << n):
        x, a, u = word & mask, (word >> m) & mask, word >> (2*m)
        c = int(2*(x.bit_count()+u) > m+n%2)
        center = mask*c
        answers.append(((x ^ center) & a)
                       | ((center & a) << m) | ((u & c) << (2*m)))
    return answers


def direct_count(n):
    """Sum over the weights i, j of x and y and their overlap k."""
    m, odd = divmod(n, 2)
    total = 0
    for u in range(1+odd):
        for v in range(1+odd):
            for i in range(m+1):
                c = int(2*(i+u) > m+odd)
                for j in range(m+1):
                    d = int(2*(j+v) > m+odd)
                    if odd and ((u & c) ^ ((1-v) & d)) != (u & v):
                        continue
                    for k in range(max(0, i+j-m), min(i, j)+1):
                        multiplicity = comb(m, i)*comb(i, k)*comb(m-i, j-k)
                        if c != d:
                            exponent = m-i-j+2*k
                        elif c == 0:
                            exponent = 2*m-i-j+k
                        else:
                            exponent = m+k
                        total += multiplicity << exponent
    return total


def respond(answers):
    """Return the least maximizing reply for every input and its win count."""
    size = len(answers)
    score, reply = 0, []
    for y in range(size):
        freq = [0]*size
        for x, ans in enumerate(answers):
            freq[ans ^ (x & y)] += 1
        count = max(freq)
        score += count
        reply.append(freq.index(count))
    return reply, score


def main():
    expected = {
        9: (31194, 31234, 31350, 31350),
        10: (101000, 101000, 101000, 101000),
        11: (316168, 316468, 317573, 317573),
        12: (1028732, 1029392, 1031732, 1031732),
    }
    print(" n    majority      Bob 1    Alice 1      Bob 2     baseline")
    for n, values in expected.items():
        alice = initial_alice(n)
        bob, b1 = respond(alice)
        alice, a1 = respond(bob)
        bob, b2 = respond(alice)
        scores = direct_count(n), b1, a1, b2
        baseline = (31 * 10**((n-3)//2) if n%2 else 10**(n//2))
        if scores != values or min(scores) <= baseline:
            raise ArithmeticError(f"Unexpected scores for n={n} {scores}")
        print(f"{n:2}", *(f"{z:10}" for z in scores), f"{baseline:12}")


if __name__ == "__main__":
    main()
