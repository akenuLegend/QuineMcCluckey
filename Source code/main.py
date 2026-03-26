import sys
import time
from PyQt6 import QtWidgets
from GUI import Ui_MainWindow
from string_wrapper import StringWrapper  # Import wrapper C

class MainWindow(QtWidgets.QMainWindow):
    def __init__(self):
        super().__init__()
        
        # Innitiate UI
        self.ui = Ui_MainWindow()
        self.ui.setupUi(self)
        
        # Initiate C library wrapper
        try:
            self.c_lib = StringWrapper()
            self.statusBar().showMessage("connected to C library successfully")
        except Exception as e:
            self.c_lib = None
            self.statusBar().showMessage(f"Error connect with C: {e}")
            self.show_message("Error", f"Cannot load lib C:\n{str(e)}")

        self.ui.excuteButton.clicked.connect(self.on_execute_clicked)

        self.setWindowTitle("Quine McCluskey Algorithm")
    
    def on_execute_clicked(self):

        variable_number = self.ui.numValueEdit.text()
        input_string = self.ui.strEdit.toPlainText()
        
        # check input data
        if not variable_number:
            self.show_message("Error", "Enter variable number!")
            return
        
        if not input_string:
            self.show_message("Error", "Enter string!")
            return
        
        # call C function
        if self.c_lib:

            result = self.c_lib.cluskey(variable_number, input_string)
            resultProgress = self.c_lib.progressPy(variable_number, input_string)
        else:
            result  = "C library not loaded."
            resultProgress = " C library not loaded."

        self.simulate_progress()

        self.ui.resultText.setText(result)
        self.ui.progressText.setText(resultProgress)
    
    def simulate_progress(self):
        """Giả lập thanh tiến trình"""
        for i in range(0, 101, 10):
            self.ui.progressBar.setValue(i)
            QtWidgets.QApplication.processEvents()  # Cập nhật UI
            time.sleep(0.05)
    
    def show_message(self, title, message):
        """pop up"""
        msg_box = QtWidgets.QMessageBox()
        msg_box.setWindowTitle(title)
        msg_box.setText(message)
        msg_box.exec()

def main():
    app = QtWidgets.QApplication(sys.argv)
    window = MainWindow()
    window.show()
    sys.exit(app.exec())

if __name__ == "__main__":
    main()

# pyuic6 GUI.ui -o GUI.py   
# tạo file .exe
# (lần đầu) pip install pyinstaller
# pyinstaller --onefile --windowed main.py
# pyinstaller --onefile --windowed --add-data "string_utils.dll;." main.py