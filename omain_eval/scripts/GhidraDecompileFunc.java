// Ghidra headless postScript (Java; Ghidra 12 ships no Jython). Same logic as GhidraDecompileFunc.py.
// Args: <func_name> <out_path>
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.Function;
import java.nio.file.*;

public class GhidraDecompileFunc extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        Function target = null;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true))
            if (f.getName().equals(a[0])) target = f;
        String code = "";
        if (target != null) {
            DecompileResults r = di.decompileFunction(target, 60, monitor);
            if (r.decompileCompleted()) code = r.getDecompiledFunction().getC();
        }
        Files.writeString(Path.of(a[1]), code);
    }
}
