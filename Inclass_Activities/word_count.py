from mrjob.job import MRJob


class MRWordCount(MRJob):

    def mapper(self, _, line):
        index = line.split("\t")[0]
        genres = line.split("\t")[8]
        for genre in genres.split(","):
            yield (genre, index)

    def reducer(self, genre, index_list):
        yield (genre, list(index_list))


if __name__ == '__main__':
    MRWordCount.run()
