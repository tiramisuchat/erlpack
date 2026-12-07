import { writeFile } from 'node:fs/promises';

const rootDir = new URL('../', import.meta.url);

await writeFile(
	new URL('dist/index.mjs', rootDir),
	`import cjs from './index.js';

const mod = typeof cjs === 'function' ? cjs : cjs.default;

export default mod;
export const pack = mod.pack;
export const unpack = mod.unpack;
`
);
