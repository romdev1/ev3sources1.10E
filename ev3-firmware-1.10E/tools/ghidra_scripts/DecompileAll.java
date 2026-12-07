// Decompile every function of the current program into a single C file + index.
//@category EV3
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

public class DecompileAll extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File outDir = new File(args.length > 0 ? args[0] : ".");
        outDir.mkdirs();
        String stem = args.length > 1 ? args[1] : currentProgram.getName();

        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.toggleCCode(true);
        di.toggleSyntaxTree(false);
        di.setSimplificationStyle("decompile");
        if (!di.openProgram(currentProgram)) {
            println("ERROR: cannot open program in decompiler");
            return;
        }

        FunctionManager fm = currentProgram.getFunctionManager();
        List<Function> funcs = new ArrayList<>();
        for (Function f : fm.getFunctions(true)) {
            funcs.add(f);
        }
        funcs.sort(Comparator.comparingLong(f -> f.getEntryPoint().getOffset()));

        PrintWriter c = new PrintWriter(new FileWriter(new File(outDir, stem + "_decompiled.c")));
        PrintWriter idx = new PrintWriter(new FileWriter(new File(outDir, stem + "_index.txt")));

        c.println("/* " + currentProgram.getName() + " : decompiled by Ghidra");
        c.println("   language " + currentProgram.getLanguageID() + ", image base "
                + currentProgram.getImageBase() + " */");
        c.println();
        idx.println("# addr      size  refs  name");

        int ok = 0, fail = 0;
        for (Function f : funcs) {
            String name = f.getName();
            long ea = f.getEntryPoint().getOffset();
            long size = f.getBody().getNumAddresses();
            int refs = currentProgram.getReferenceManager().getReferenceCountTo(f.getEntryPoint());

            if (f.isThunk()) {
                idx.printf("%08x %6d %5d %s (thunk)%n", ea, size, refs, name);
                continue;
            }

            idx.printf("%08x %6d %5d %s%n", ea, size, refs, name);
            c.println("/* ---------------------------------------------------------------- */");
            c.println("/* " + name + " @ " + f.getEntryPoint() + "  (" + size + " bytes) */");
            DecompileResults r = di.decompileFunction(f, 180, monitor);
            if (r != null && r.decompileCompleted() && r.getDecompiledFunction() != null) {
                c.println(r.getDecompiledFunction().getC());
                ok++;
            } else {
                c.println("// DECOMPILATION FAILED: "
                        + (r != null ? r.getErrorMessage() : "null result"));
                fail++;
            }
            c.println();
        }
        c.close();
        idx.close();
        di.dispose();
        println("DecompileAll: ok=" + ok + " failed=" + fail + " total=" + funcs.size());
    }
}
