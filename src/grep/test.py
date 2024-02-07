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

PATERNS = ["grep", "he",  "h.", ".p", "."]
# PATERNS = ["grep", "h.", ".", ".p", "Father"]

# TEST_FILES = ["test.txt", "test2.txt", "test3.txt"]
TEST_FILES = ["test.txt", "test2.txt", "test3.txt", "*.txt"]



def main():
    try:
        print('\n'+'='*25+'TEST'+'='*25)
        os.system("rm -rf .test.tmp")
        os.system("rm -rf .test2.tmp")

        counter_suc = 0
        counter_fail = 0

        for cobinations_flags in list(combinations(FLAGS, len(FLAGS))):
            for i in all_subsets(cobinations_flags):
                for TEST_FILE in TEST_FILES:
                    for PATTERN in PATERNS:
                        os.system(f"grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} {TEST_FILE} >> .test.tmp")
                        os.system(f"./s21_grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} {TEST_FILE} >> .test2.tmp")
                        with open(".test.tmp", "r", encoding='latin-1') as f:
                            with open(".test2.tmp", "r", encoding='latin-1') as f2:
                                if f2.read() == f.read():
                                    counter_suc+=1
                                    print(Fore.GREEN, f"Test with flag grep {PATTERN} {' '.join(i)} {TEST_FILE} - successful")
                                else:
                                    counter_fail+=1
                                    print(Fore.RED, f"Test with flag grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} {TEST_FILE} - FAIL")
                        
                        os.system("rm -rf .test.tmp")
                        os.system("rm -rf .test2.tmp")

                os.system(f"grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} >> .test.tmp")
                os.system(f"./s21_grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} >> .test2.tmp")
                with open(".test.tmp", "r", encoding='latin-1') as f:
                    with open(".test2.tmp", "r", encoding='latin-1') as f2:
                        if f2.read() == f.read():
                            counter_suc+=1
                            print(Fore.GREEN, f"Test with flag grep {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} - successful")
                        else:
                            counter_fail+=1
                            print(Fore.RED, f"Test with flag grep {FLAG_PATTERN} {PATTERN} {' '.join(i)} -f pattern.txt {TEST_FILE} - FAIL")
                
                os.system("rm -rf .test.tmp")
                os.system("rm -rf .test2.tmp")

        print(Fore.GREEN, f'\n\n Successful: {counter_suc}')
        print(Fore.RED, f'Fald: {counter_fail}')
        print(Fore.WHITE, f'All: {counter_fail+counter_suc}')

    except Exception as e:
        print(Fore.YELLOW, f"ERROR: {e}\nFLAG:")
        os.system("rm .test.tmp")

if __name__ == '__main__':
    main()
