from mrjob.job import MRJob
import re

class MRGrep(MRJob):

    def mapper(self, _, line):
        match = re.search(r"(_[\w]+_)", line)
        if match:
            yield (match.group(1), line)

    def reducer(self, word, lines):
        for current_line in lines:
            yield (word, current_line)

if __name__ == '__main__':
    MRGrep.run()