function flat<T>(array: Array<T>, res: Array<T> = []) {
    for (const el of array) {
        if (Array.isArray(el)) {
            return flat(el, res);
        }
        res.push(el);
    }
    return res;
}

const test = [1, 2, [3, 4, [5, [6, [7, [8, { a: "b", b: [1, 2] }]]]]]];
const result = flat(test);

console.log(result);
