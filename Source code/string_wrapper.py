import ctypes
import os
import platform

class StringWrapper:
    def __init__(self):
        """load C library"""
        # Xác định tên file theo hệ điều hành
        if platform.system() == 'Windows':
            lib_name = 'string_utils.dll'
        else:
            lib_name = './string_utils.so'
        
        dll_path = os.path.join(os.path.dirname(__file__), lib_name)
        
        try:
            self.lib = ctypes.CDLL(dll_path)
            self._setup_functions()
            print("load string_utils.dll success!")
        except Exception as e:
            print(f"error load DLL: {e}")
            raise
    
    def _setup_functions(self):
        """configure function runCode of C"""
        # Hàm concatenate_strings
        self.lib.runCode.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
        self.lib.runCode.restype = ctypes.c_char_p
        self.lib.progress.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
        self.lib.progress.restype = ctypes.c_char_p
    
    def cluskey(self, num, string):
        """ do algorithm cluskey """
        try:
            result = self.lib.runCode(
                num.encode('utf-8'), 
                string.encode('utf-8')
            )
            print("find result success!")
            return result.decode('utf-8')
        except Exception as e:
            return f"error: {str(e)}"

    def progressPy(self, num, string):
        try:
            progressResult = self.lib.progress(
                num.encode('utf-8'), 
                string.encode('utf-8')
            )
            print("save progress success!")
            return progressResult.decode('utf-8')
        except Exception as e:
            return f"error: {str(e)}"       