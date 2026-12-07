// Disassemble every function into a text file.
//@category EV3
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.address.AddressSetView;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

public class DisasmAll extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File out = new File(args.length > 0 ? args[0] : "disasm.txt");
        PrintWriter w = new PrintWriter(new FileWriter(out));

        List<Function> funcs = new ArrayList<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            funcs.add(f);
        }
        funcs.sort(Comparator.comparingLong(f -> f.getEntryPoint().getOffset()));

        for (Function f : funcs) {
            if (f.isThunk()) {
                continue;
            }
            w.println("================================================");
            w.println(f.getName() + " @ " + f.getEntryPoint());
            w.println("================================================");
            AddressSetView body = f.getBody();
            Instruction ins = currentProgram.getListing().getInstructionAt(body.getMinAddress());
            while (ins != null && body.contains(ins.getAddress())) {
                w.printf("%s  %-8s %s%n", ins.getAddress(),
                        ins.getBytes() != null ? toHex(ins.getBytes()) : "",
                        ins.toString());
                ins = ins.getNext();
            }
            w.println();
        }
        w.close();
        println("DisasmAll wrote " + out);
    }

    private String toHex(byte[] b) {
        StringBuilder sb = new StringBuilder();
        for (byte x : b) {
            sb.append(String.format("%02x", x));
        }
        return sb.toString();
    }
}
