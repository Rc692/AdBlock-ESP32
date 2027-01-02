const { test, expect } = require('@playwright/test');

const initial = [
  { domain: 'router.home.arpa', match: 'exact', type: 'A', target: '192.168.1.1', enabled: true },
  { domain: 'lab.home.arpa', match: 'wildcard', type: 'CNAME', target: 'router.home.arpa', enabled: false }
];

async function installApi(page, options = {}) {
  let rules = structuredClone(options.rules || initial);
  const calls = [];
  await page.route('**/api/rewrites**', async route => {
    const request = route.request();
    if (request.method() === 'GET') {
      if (options.disconnected) return route.abort('failed');
      if (options.getStatus) return route.fulfill({ status: options.getStatus, contentType: 'application/json', body: JSON.stringify({ ok: false, error: `HTTP ${options.getStatus}` }) });
      return route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify({ ok: true, ready: true, persistence: 'ok', used: rules.length, capacity: 64, rules }) });
    }
    const params = new URLSearchParams(request.postData() || '');
    calls.push({ path: new URL(request.url()).pathname, method: request.method(), headers: request.headers(), fields: Object.fromEntries(params) });
    if (options.postStatus) return route.fulfill({ status: options.postStatus, contentType: 'application/json', body: JSON.stringify({ ok: false, error: `HTTP ${options.postStatus}` }) });
    if (params.has('delay')) await new Promise(resolve => setTimeout(resolve, 300));
    const key = r => `${r.domain}|${r.match}|${r.type}`;
    const rule = { domain: params.get('domain'), match: params.get('match'), type: params.get('type'), target: params.get('target'), enabled: params.get('enabled') === '1' };
    const pathname = new URL(request.url()).pathname;
    if (pathname.endsWith('/add')) {
      if (rules.length >= 64) return route.fulfill({ status: 507, contentType: 'application/json', body: JSON.stringify({ ok: false, error: 'Limite de 64 registros atingido.' }) });
      rules.push(rule);
    } else if (pathname.endsWith('/edit')) {
      const oldKey = `${params.get('oldDomain')}|${params.get('oldMatch')}|${params.get('oldType')}`;
      rules = rules.map(item => key(item) === oldKey ? rule : item);
    } else if (pathname.endsWith('/toggle')) {
      rules = rules.map(item => key(item) === key(rule) ? { ...item, enabled: rule.enabled } : item);
    } else if (pathname.endsWith('/delete')) {
      rules = rules.filter(item => key(item) !== key(rule));
    }
    return route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify({ ok: true }) });
  });
  return calls;
}

async function openRewrites(page) {
  await page.goto('/index.html#rewrites');
  await expect(page.locator('#rewrite-capacity')).toContainText('registros DNS');
}

test('abre DNS Rewrites e carrega dados da API', async ({ page }) => {
  await installApi(page); await openRewrites(page);
  await expect(page.locator('#page-rewrites')).toBeVisible();
  await expect(page.locator('#rewrites-body')).toContainText('router.home.arpa');
  await expect(page.locator('#rewrites-body')).toContainText('lab.home.arpa');
  await expect(page.locator('#rewrite-persistence')).toContainText('LittleFS');
});

test('busca filtra os registros exibidos', async ({ page }) => {
  await installApi(page); await openRewrites(page);
  await page.locator('#rewrite-search').fill('lab.');
  const visibleDomains = page.locator('#rewrites-body td:nth-child(2)');
  await expect(visibleDomains).toHaveCount(1);
  await expect(visibleDomains.first()).toContainText('lab.home.arpa');
});

test('adiciona regra e envia campos esperados pelo firmware', async ({ page }) => {
  const calls = await installApi(page); await openRewrites(page);
  await page.locator('#rewrite-domain').fill('printer.home.arpa');
  await page.locator('#rewrite-target').fill('192.168.1.20');
  await page.locator('#rewrite-submit').click();
  await expect(page.locator('#rewrites-body')).toContainText('printer.home.arpa');
  const call = calls.find(item => item.path.endsWith('/add'));
  expect(call.fields).toMatchObject({ domain: 'printer.home.arpa', match: 'exact', type: 'A', target: '192.168.1.20', enabled: '1' });
  expect(call.headers['x-requested-with']).toBe('AdBlock-ESP32');
  await expect(page.getByRole('status').filter({ hasText: 'Regra DNS gravada' })).toBeVisible();
});

test('edita regra existente', async ({ page }) => {
  const calls = await installApi(page); await openRewrites(page);
  await page.locator('[data-action="edit"][data-key="router.home.arpa|exact|A"]').click();
  await page.locator('#rewrite-target').fill('192.168.1.9');
  await page.locator('#rewrite-submit').click();
  await expect(page.locator('#rewrites-body')).toContainText('192.168.1.9');
  expect(calls.find(item => item.path.endsWith('/edit')).fields).toMatchObject({ oldDomain: 'router.home.arpa', oldMatch: 'exact', oldType: 'A', target: '192.168.1.9' });
});

test('ativa e desativa uma regra', async ({ page }) => {
  const calls = await installApi(page); await openRewrites(page);
  await page.locator('[data-action="toggle"][data-key="lab.home.arpa|wildcard|CNAME"]').click();
  await expect(page.locator('#rewrites-body tr').filter({ hasText: 'lab.home.arpa' })).toContainText('Ativa');
  expect(calls.find(item => item.path.endsWith('/toggle')).fields.enabled).toBe('1');
  await page.locator('[data-action="toggle"][data-key="lab.home.arpa|wildcard|CNAME"]').click();
  await expect(page.locator('#rewrites-body tr').filter({ hasText: 'lab.home.arpa' })).toContainText('Pausada');
});

test('exclui após confirmação', async ({ page }) => {
  const calls = await installApi(page); await openRewrites(page);
  page.once('dialog', dialog => dialog.accept());
  await page.locator('[data-action="delete"][data-key="router.home.arpa|exact|A"]').click();
  const remainingDomains = page.locator('#rewrites-body td:nth-child(2)');
  await expect(remainingDomains).toHaveCount(1);
  await expect(remainingDomains.first()).toContainText('lab.home.arpa');
  expect(calls.some(item => item.path.endsWith('/delete'))).toBeTruthy();
});

test('mostra carregamento enquanto uma gravação está pendente', async ({ page }) => {
  await installApi(page); await openRewrites(page);
  await page.route('**/api/rewrites/add', async route => {
    await new Promise(resolve => setTimeout(resolve, 350));
    await route.fulfill({ status: 200, contentType: 'application/json', body: '{"ok":true}' });
  });
  await page.locator('#rewrite-domain').fill('wait.home.arpa'); await page.locator('#rewrite-target').fill('192.168.1.8');
  const submit = page.locator('#rewrite-submit');
  await submit.click();
  await expect(submit).toHaveAttribute('aria-busy', 'true');
  await expect(submit).toBeDisabled();
  await expect(submit).not.toHaveAttribute('aria-busy', 'true', { timeout: 3000 });
});

for (const status of [401, 403]) test(`trata HTTP ${status} sem sucesso falso`, async ({ page }) => {
  await installApi(page, { postStatus: status }); await openRewrites(page);
  await page.locator('#rewrite-domain').fill('denied.home.arpa'); await page.locator('#rewrite-target').fill('192.168.1.7');
  await page.locator('#rewrite-submit').click();
  await expect(page.getByRole('alert')).toContainText(`HTTP ${status}`);
  await expect(page.getByRole('status').filter({ hasText: 'Regra DNS gravada' })).toHaveCount(0);
});

test('recusa a 65ª regra e não mostra sucesso', async ({ page }) => {
  const rules = Array.from({ length: 64 }, (_, i) => ({ domain: `host-${i}.home.arpa`, match: 'exact', type: 'A', target: `192.168.1.${i % 250 + 1}`, enabled: true }));
  await installApi(page, { rules }); await openRewrites(page);
  await page.locator('#rewrite-domain').fill('overflow.home.arpa'); await page.locator('#rewrite-target').fill('192.168.1.99');
  await page.locator('#rewrite-submit').click();
  await expect(page.getByRole('alert')).toContainText('Limite de 64');
  await expect(page.getByRole('status').filter({ hasText: 'Regra DNS gravada' })).toHaveCount(0);
});

test('estado desconectado desativa controles e não finge sucesso', async ({ page }) => {
  await installApi(page, { disconnected: true });
  await page.goto('/index.html#rewrites');
  await expect(page.locator('#rewrite-submit')).toBeDisabled();
  await expect(page.locator('#rewrite-persistence')).toHaveClass(/is-error/);
  await expect(page.locator('#rewrite-persistence')).not.toBeEmpty();
  await expect(page.getByRole('status').filter({ hasText: 'Regra DNS gravada' })).toHaveCount(0);
});

test('erro HTTP ao carregar informa falha e mantém formulário desativado', async ({ page }) => {
  await installApi(page, { getStatus: 500 }); await page.goto('/index.html#rewrites');
  await expect(page.locator('#rewrite-submit')).toBeDisabled();
  await expect(page.locator('#rewrite-persistence')).toContainText('HTTP 500');
});
