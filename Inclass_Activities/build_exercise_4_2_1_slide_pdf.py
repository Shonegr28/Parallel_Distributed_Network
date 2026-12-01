"""One-page PDF for Module 4 Ch2 Ex 4.2.1 intro slide (fpdf2)."""
from fpdf import FPDF


def main():
    pdf = FPDF(format="letter")
    pdf.set_auto_page_break(auto=True, margin=18)
    pdf.add_page()
    pdf.set_font("Helvetica", "B", 14)
    pdf.multi_cell(0, 8, "Exercise 4.2.1 - Data and example MapReduce programs")
    pdf.ln(4)
    pdf.set_font("Helvetica", "", 10)

    paragraphs = [
        "Please download rdu-weather-history.csv, which tabulates the weather data "
        "collected from 2007 to 2019 at Raleigh-Durham International Airport. "
        "It was obtained from https://catalog.data.gov/dataset/local-weather-archive",
        "This CSV file contains a total of 4735 rows and each row includes multiple "
        "fields of the daily weather measurements. A MapReduce program, "
        "temperature_lowest_month.py, was developed to (1) read this CSV file, "
        "(2) extract the minimum temperatures for these 4735 days, (3) find the "
        "lowest minimum temperature in every month, and (4) print out the lowest "
        "minimum temperatures for the 12 months.",
        "An alternative implementation, temperature_lowest_month_loop.py, shows how "
        "to use a for loop to explicitly iterate through the list of values per key "
        "returned by the mapper.",
        "Please download and use these MapReduce programs as examples for this exercise.",
        "If you want to test this program, please first install the mrjob library:",
    ]
    for p in paragraphs:
        pdf.multi_cell(0, 5, p)
        pdf.ln(2)

    pdf.set_font("Courier", "", 9)
    pdf.multi_cell(0, 5, "  pip install mrjob")
    pdf.ln(1)
    pdf.set_font("Helvetica", "", 10)
    pdf.multi_cell(0, 5, "and then execute in a shell:")
    pdf.ln(1)
    pdf.set_font("Courier", "", 9)
    pdf.multi_cell(0, 5, "  python temperature_lowest_month.py rdu-weather-history.csv > output.txt")

    out = "Module4_Chapter2_Exercise4.2.1_replacement_slide.pdf"
    pdf.output(out)
    print(out)


if __name__ == "__main__":
    main()
