# Ghidra headless postScript (Jython). Args: <func_name> <out_path>
from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor
args = getScriptArgs(); name, outp = args[0], args[1]
di = DecompInterface(); di.openProgram(currentProgram)
fm = currentProgram.getFunctionManager(); target = None
for f in fm.getFunctions(True):
    if f.getName() == name: target = f
code = ""
if target is not None:
    r = di.decompileFunction(target, 60, ConsoleTaskMonitor())
    if r.decompileCompleted(): code = r.getDecompiledFunction().getC()
open(outp, "w").write(code)
