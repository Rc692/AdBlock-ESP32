const { defineConfig } = require('@playwright/test');
const path = require('node:path');
const os = require('node:os');

module.exports = defineConfig({
  testDir: __dirname,
  testMatch: 'dns-rewrites.ui.spec.cjs',
  fullyParallel: false,
  reporter: [['list']],
  outputDir: path.join(os.tmpdir(), 'adblock-playwright-results'),
  timeout: 15000,
  use: { browserName: 'chromium', headless: true, baseURL: 'http://127.0.0.1:4179' }
});
