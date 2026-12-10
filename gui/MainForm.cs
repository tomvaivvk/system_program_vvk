using System.Globalization;
using System.Text;

namespace StudentResultsGui;

internal sealed class MainForm : Form
{
    private readonly TextBox inputBox = new();
    private readonly TextBox outputBox = new();
    private readonly ComboBox calculationChoice = new();
    private string? resultText;

    public MainForm()
    {
        Text = "Studentų galutiniai balai";
        StartPosition = FormStartPosition.CenterScreen;
        MinimumSize = new Size(850, 580);
        Size = new Size(1050, 700);
        Font = new Font("Segoe UI", 10);

        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 5,
            Padding = new Padding(12)
        };
        root.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        root.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 50));
        root.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 50));
        Controls.Add(root);

        var toolbar = new FlowLayoutPanel
        {
            Dock = DockStyle.Fill,
            AutoSize = true,
            WrapContents = false,
            Padding = new Padding(0, 0, 0, 8)
        };
        var openButton = new Button { Text = "Atidaryti failą...", AutoSize = true };
        openButton.Click += OpenFile;
        var calculateButton = new Button { Text = "Skaičiuoti", AutoSize = true };
        calculateButton.Click += Calculate;
        var saveButton = new Button { Text = "Išsaugoti rezultatą...", AutoSize = true };
        saveButton.Click += SaveFile;

        toolbar.Controls.Add(openButton);
        toolbar.Controls.Add(calculateButton);
        toolbar.Controls.Add(saveButton);
        toolbar.Controls.Add(new Label
        {
            Text = "Galutinis pagal:",
            AutoSize = true,
            Padding = new Padding(10, 7, 0, 0)
        });

        calculationChoice.DropDownStyle = ComboBoxStyle.DropDownList;
        calculationChoice.Items.AddRange(["Namų darbų vidurkį", "Namų darbų medianą"]);
        calculationChoice.SelectedIndex = 0;
        calculationChoice.Width = 190;
        toolbar.Controls.Add(calculationChoice);
        root.Controls.Add(toolbar, 0, 0);

        root.Controls.Add(new Label
        {
            Text = "Duomenys (vardas pavardė ND1 ... NDn egzaminas; po vieną studentą eilutėje):",
            AutoSize = true,
            Padding = new Padding(0, 0, 0, 5)
        }, 0, 1);
        ConfigureTextBox(inputBox, readOnly: false);
        inputBox.PlaceholderText = "Pvz. Arvydas Sabonis 8 9 10 6 10 9";
        root.Controls.Add(inputBox, 0, 2);

        root.Controls.Add(new Label
        {
            Text = "Apskaičiuoti rezultatai:",
            AutoSize = true,
            Padding = new Padding(0, 8, 0, 5)
        }, 0, 3);
        ConfigureTextBox(outputBox, readOnly: true);
        root.Controls.Add(outputBox, 0, 4);
    }

    private static void ConfigureTextBox(TextBox textBox, bool readOnly)
    {
        textBox.Dock = DockStyle.Fill;
        textBox.Multiline = true;
        textBox.ScrollBars = ScrollBars.Both;
        textBox.WordWrap = false;
        textBox.AcceptsReturn = true;
        textBox.AcceptsTab = true;
        textBox.ReadOnly = readOnly;
        textBox.Font = new Font("Consolas", 10);
    }

    private void OpenFile(object? sender, EventArgs e)
    {
        using var dialog = new OpenFileDialog
        {
            Title = "Pasirinkite studentų duomenų failą",
            Filter = "Tekstiniai failai (*.txt)|*.txt|Visi failai (*.*)|*.*",
            CheckFileExists = true,
            Multiselect = false
        };

        if (dialog.ShowDialog(this) != DialogResult.OK)
        {
            return;
        }

        try
        {
            inputBox.Text = File.ReadAllText(dialog.FileName);
            outputBox.Clear();
            resultText = null;
        }
        catch (IOException exception)
        {
            ShowError($"Nepavyko perskaityti failo:\n{exception.Message}");
        }
        catch (UnauthorizedAccessException exception)
        {
            ShowError($"Nėra teisių perskaityti failą:\n{exception.Message}");
        }
    }

    private void Calculate(object? sender, EventArgs e)
    {
        try
        {
            var students = ParseStudents(inputBox.Text);
            if (students.Count == 0)
            {
                throw new FormatException("Įveskite bent vieną studento įrašą.");
            }

            bool useMedian = calculationChoice.SelectedIndex == 1;
            resultText = FormatResults(students, useMedian);
            outputBox.Text = resultText;
        }
        catch (FormatException exception)
        {
            ShowError(exception.Message);
        }
    }

    private void SaveFile(object? sender, EventArgs e)
    {
        if (string.IsNullOrEmpty(resultText))
        {
            ShowError("Pirmiausia apskaičiuokite rezultatus.");
            return;
        }

        using var dialog = new SaveFileDialog
        {
            Title = "Išsaugoti studentų rezultatus",
            Filter = "Tekstiniai failai (*.txt)|*.txt|Visi failai (*.*)|*.*",
            DefaultExt = "txt",
            AddExtension = true,
            OverwritePrompt = true,
            FileName = "rezultatai.txt"
        };

        if (dialog.ShowDialog(this) != DialogResult.OK)
        {
            return;
        }

        try
        {
            File.WriteAllText(dialog.FileName, resultText, new UTF8Encoding(encoderShouldEmitUTF8Identifier: false));
            MessageBox.Show(this, "Rezultatai išsaugoti.", "Išsaugota",
                MessageBoxButtons.OK, MessageBoxIcon.Information);
        }
        catch (IOException exception)
        {
            ShowError($"Nepavyko išsaugoti failo:\n{exception.Message}");
        }
        catch (UnauthorizedAccessException exception)
        {
            ShowError($"Nėra teisių išsaugoti failą:\n{exception.Message}");
        }
    }

    private static List<StudentRow> ParseStudents(string text)
    {
        var students = new List<StudentRow>();
        string[] lines = text.Split(["\r\n", "\n"], StringSplitOptions.None);
        int firstNonEmptyLine = Array.FindIndex(lines, value => !string.IsNullOrWhiteSpace(value));

        for (int index = 0; index < lines.Length; index++)
        {
            string line = lines[index].Trim();
            if (line.Length == 0)
            {
                continue;
            }

            string[] fields = line.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);
            if (students.Count == 0 && index == firstNonEmptyLine && IsHeader(fields))
            {
                continue;
            }

            if (fields.Length < 4)
            {
                throw InvalidLine(index, "reikia vardo, pavardės, ND pažymio ir egzamino pažymio");
            }

            var grades = new List<int>(fields.Length - 2);
            bool validGrades = true;
            for (int fieldIndex = 2; fieldIndex < fields.Length; fieldIndex++)
            {
                if (!int.TryParse(fields[fieldIndex], NumberStyles.Integer, CultureInfo.InvariantCulture, out int grade)
                    || grade < 0 || grade > 10)
                {
                    validGrades = false;
                    break;
                }
                grades.Add(grade);
            }

            if (!validGrades)
            {
                throw InvalidLine(index, "pažymiai turi būti sveikieji skaičiai nuo 0 iki 10");
            }

            int exam = grades[^1];
            grades.RemoveAt(grades.Count - 1);
            students.Add(new StudentRow(fields[0], fields[1], grades, exam));
        }

        return students;
    }

    private static bool IsHeader(string[] fields)
    {
        if (fields.Length < 2)
        {
            return false;
        }

        bool firstIsName = string.Equals(fields[0], "Vardas", StringComparison.OrdinalIgnoreCase);
        bool secondIsName = string.Equals(fields[1], "Vardas", StringComparison.OrdinalIgnoreCase);
        bool firstIsSurname = IsSurnameHeader(fields[0]);
        bool secondIsSurname = IsSurnameHeader(fields[1]);
        return (firstIsName && secondIsSurname) || (firstIsSurname && secondIsName);
    }

    private static bool IsSurnameHeader(string value) =>
        string.Equals(value, "Pavarde", StringComparison.OrdinalIgnoreCase)
        || string.Equals(value, "Pavardė", StringComparison.OrdinalIgnoreCase);

    private static string FormatResults(List<StudentRow> students, bool useMedian)
    {
        students.Sort((left, right) =>
        {
            int surnameOrder = StringComparer.CurrentCultureIgnoreCase.Compare(left.Surname, right.Surname);
            return surnameOrder != 0
                ? surnameOrder
                : StringComparer.CurrentCultureIgnoreCase.Compare(left.Name, right.Name);
        });

        const int surnameWidth = 20;
        const int nameWidth = 20;
        var output = new StringBuilder();
        output.Append("Pavardė".PadRight(surnameWidth))
            .Append("Vardas".PadRight(nameWidth))
            .AppendLine(useMedian ? "Galutinis (Med.)" : "Galutinis (Vid.)");
        output.AppendLine(new string('-', surnameWidth + nameWidth + 16));

        foreach (StudentRow student in students)
        {
            double homeworkResult = useMedian ? student.Median : student.Average;
            double finalGrade = 0.4 * homeworkResult + 0.6 * student.Exam;
            output.Append(student.Surname.PadRight(surnameWidth))
                .Append(student.Name.PadRight(nameWidth))
                .AppendLine(finalGrade.ToString("F2", CultureInfo.InvariantCulture).PadLeft(16));
        }

        return output.ToString();
    }

    private static FormatException InvalidLine(int zeroBasedLine, string explanation) =>
        new($"Klaida {zeroBasedLine + 1}-oje eilutėje: {explanation}.");

    private void ShowError(string message) =>
        MessageBox.Show(this, message, "Klaida", MessageBoxButtons.OK, MessageBoxIcon.Error);

    private sealed record StudentRow(string Name, string Surname, List<int> Homework, int Exam)
    {
        public double Average => Homework.Average();

        public double Median
        {
            get
            {
                int[] ordered = Homework.Order().ToArray();
                int middle = ordered.Length / 2;
                return ordered.Length % 2 == 0
                    ? (ordered[middle - 1] + ordered[middle]) / 2.0
                    : ordered[middle];
            }
        }
    }
}
