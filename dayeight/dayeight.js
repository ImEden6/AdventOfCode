document.getElementById("inputFile").addEventListener("change", async (event) => {
    const file = event.target.files[0];
    const input = await file.text();

    const seed = input.match(/Seed: (\w+)/)[1];
    const passwordStart = Number(input.match(/Password start: (\d+)/)[1]);
    const passwordLength = Number(input.match(/Password length: (\d+)/)[1]);

    const letterAt = (p) => {
        while (p > seed.length) {
            const past = p - seed.length;
            const n = Math.ceil((Math.sqrt(8 * past + 1) - 1) / 2);
            const k = past - n * (n - 1) / 2;
            p = 2 * n - k;
        }
        return seed[p - 1];
    };

    const passwordAt = (start) => {
        let password = "";
        for (let i = 0; i < passwordLength; i++) {
            password += letterAt(start + i);
        }
        return password;
    };

    console.log("part 1:", passwordAt(passwordStart));
    console.log("part 2:", passwordAt(passwordStart + 1e14));
});
