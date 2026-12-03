// 🍃 chill — website interactivity

document.addEventListener("DOMContentLoaded", () => {
    const codeInput = document.getElementById("code-input");
    const playOutput = document.getElementById("play-output");
    const runBtn = document.getElementById("run-btn");

    // Very simple frontend simulator for demo purposes only.
    // Real execution happens via the compiled C interpreter (`make` + ./chill).
    function simulateChill(code) {
        const lines = code.split(/\r?\n/).map(l => l.trim()).filter(Boolean);
        const output = [];
        const vars = {};

        for (let i = 0; i < lines.length; i++) {
            const line = lines[i];
            if (!line || line.startsWith("#")) continue;

            // say "..." or say var
            const sayMatch = line.match(/^say\s+(.+)$/);
            if (sayMatch) {
                let expr = sayMatch[1].replace(/"/g, "");
                // replace vars
                Object.keys(vars).forEach(k => {
                    expr = expr.replace(new RegExp(k, "g"), vars[k]);
                });
                output.push(expr);
                continue;
            }

            // name is "Riad" or age is 20
            const assignMatch = line.match(/^([\w\s]+)\s+is\s+(.+)$/);
            if (assignMatch) {
                let name = assignMatch[1].trim();
                let val = assignMatch[2].trim();
                if (val.startsWith('"') && val.endsWith('"')) val = val.slice(1, -1);
                vars[name] = val;
                continue;
            }

            // repeat n times
            const repeatMatch = line.match(/^repeat\s+(\d+)\s+times$/);
            if (repeatMatch) {
                const n = parseInt(repeatMatch[1]);
                const block = [];
                i++;
                while (i < lines.length && lines[i] !== "end") {
                    block.push(lines[i]);
                    i++;
                }
                for (let r = 0; r < n; r++) {
                    block.forEach(b => {
                        const s = simulateChill(b);
                        if (s) output.push(s);
                    });
                }
                continue;
            }

            // to greet someone: ... end
            const funcMatch = line.match(/^to\s+(\w+)\s+(.+):$/);
            if (funcMatch) continue; // skip def in demo

            // greet "Riad"
            const callMatch = line.match(/^(\w+)\s+"([^"]+)"$/);
            if (callMatch) {
                output.push("hello " + callMatch[2] + "! stay chill 🌿");
                continue;
            }

            // what is your name? -> n  (demo: use "Visitor")
            const inputMatch = line.match(/^what\s+.+\?\s*->\s*(\w+)$/);
            if (inputMatch) {
                vars[inputMatch[1]] = "Visitor";
                continue;
            }

            output.push("// (demo) " + line);
        }

        return output.join("\n");
    }

    runBtn.addEventListener("click", () => {
        const code = codeInput.value;
        runBtn.textContent = "Running...";
        runBtn.disabled = true;

        setTimeout(() => {
            try {
                const result = simulateChill(code);
                playOutput.textContent = result || "(no output)";
            } catch (e) {
                playOutput.textContent = "chill error: " + e.message;
            }
            runBtn.textContent = "Run";
            runBtn.disabled = false;
        }, 400);
    });

    // Allow Ctrl+Enter to run
    codeInput.addEventListener("keydown", (e) => {
        if ((e.ctrlKey || e.metaKey) && e.key === "Enter") {
            runBtn.click();
        }
    });
});
