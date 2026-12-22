import sys

def check_pattern(p, s):
    p_ = [x for x in p]
    s_ = [x for x in s]

    c = [(x == y) or (y == '?') for x, y in zip(p_, s_)]

    return all(c)


colours = 'roygbv'
n_col = len(colours)

data = []
fn = sys.argv[1]
f = open(fn, 'r')
for l in f.readlines():
    data.append(l.strip('\n'))

n_str = len(data)

n_ins = 0
for s in data:
    i_ins = 0
    n_char = len(s)

    # Try building up a test pattern from the first characters of the
    # string
    # for i in range(1, n_char):
    p = ''
    i = 1  # pattern length
    m = False
    while (not m):  # assumes it is possible to match the string
        n_rep = -(n_char // -i)    # upside-down floor -> ceiling
        p0 = s[0:i]

        # Now deal with ?
        n_q = sum([x == '?' for x in p0])

        # Construct all possible colour permutations
        n_p = n_q * n_col
        colours_p = []  # [[] for x in range(n_p)]
        for ip in range(n_p):
            ic = ip % n_col
            iq = ip // n_col
            #print(ip, ic, iq)
            colours_p.append(colours[ic])

        # print(colours_p)

        for jc in range(n_col):
            if m: break
            p0q = p0

            # Now replace colours in order
            for jq in range(n_q):
                ip = jc + jq * n_col
                p0q = p0q.replace('?', colours_p[ip], 1) # print(iq, ic, colours[ic])
                # if n_q > 1: print(jq, p0q, s)
            p0q = p0q * (n_rep + 1)  # +1 for shifting

            # The string can also be shifted by one i times in order to make a
            # new string
            for j in range(i):
                p = p0q[j:n_char+j]
                if check_pattern(p, s):
                    i_ins = i
                    n_ins += i
                    m = True
                    break

        i += 1
    # if n_q > 1: exit()
    # if i_ins > 5: print(s, p, i_ins)
    print(s, p, i_ins)

print(n_ins)


