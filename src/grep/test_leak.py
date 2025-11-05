import os
from colorama import init, Fore, Back, Style
import random
import time
from itertools import chain, combinations

def all_subsets(ss):
    return chain(*map(lambda x: combinations(ss, x), range(0, len(ss)+1)))

FLAG_PATTERN = '-e'

FLAG_PATTERN_FILE = '-f'

FLAGS = [
    '-v',
    '-c',
    '-l',
    '-n',
    '-i',
    '-s',
    '-o',
    '-h'
]

PATERNS = ["he",  "h.", "."]

TEST_FILES = ["test.txt", "*.txt"]


def main():
    try:
        print('\n'+'='*25+'TEST'+'='*25)
        os.system("rm -rf .testleak.tmp")

        counter_suc = 0
        counter_fail = 0

        for cobinations_flags in list(combinations(FLAGS, len(FLAGS))):
            for i in all_subsets(cobinations_flags):
                for TEST_FILE in TEST_FILES:
                    for PATTERN in PATERNS:
                        os.system(f"leaks -quiet -atExit -- ./s21_grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} {TEST_FILE} >> .testleak.tmp")
                        with open(".testleak.tmp", "r", encoding="utf-8") as f:
                            data = f.read()
                            if "0 leaks for 0 total leaked bytes." in data:
                                counter_suc+=1
                                print(Fore.GREEN, f"Test leaks with flag grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} {TEST_FILE} - successful")
                            else:
                                counter_suc+=1
                                print(Fore.RED, f"Test leaks with flag grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} {TEST_FILE} - FAIL")
                        os.system("rm -rf .testleak.tmp")
                        
                os.system(f"leaks -quiet -atExit -- ./s21_grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} >> .testleak.tmp")
                with open(".testleak.tmp", "r", encoding="utf-8") as f:
                    data = f.read()
                    if "0 leaks for 0 total leaked bytes." in data:
                        counter_suc+=1
                        print(Fore.GREEN, f"Test leaks with flag grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} - successful")
                    else:
                        counter_suc+=1
                        print(Fore.RED, f"Test leaks with flag grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} - FAIL")
                os.system("rm -rf .testleak.tmp")

        print(Fore.GREEN, f'\n\n Successful: {counter_suc}')
        print(Fore.RED, f'Fald: {counter_fail}')
        print(Fore.WHITE, f'All: {counter_fail+counter_suc}')


    except Exception as e:
        print(Fore.YELLOW, f"ERROR: {e}\nFLAG:")
        os.system("rm .testleak.tmp")

if __name__ == '__main__':
    main()
