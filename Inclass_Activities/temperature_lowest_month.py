from mrjob.job import MRJob

class MRAveTemperature(MRJob):

    def mapper(self, _, line):
        fields = line.split(";")
        if fields[0] != "date":
            month = fields[0].split("-")[1]
            temperature = float(fields[1])
            yield (month, [temperature, 1])

    def combiner(self, month, list):
        total_temp = 0;
        total_count = 0;
        for temp, count in list:
            total_temp += temp
            total_count += count
        yield (month, [total_temp, total_count])

    def reducer(self, month, list):
        total_temp = 0;
        total_count = 0;
        for temp, count in list:
            total_temp += temp
            total_count += count
        yield (month, total_temp / total_count)

if __name__ == '__main__':
    MRAveTemperature.run()