# SQL Injection Live Demo — Slides 60–61

**Goal (3 minutes):** Demonstrate how unparameterized SQL queries pass normal functional tests yet collapse under malicious input—and how parameterized queries (`?` / `$1`) eliminate the entire flaw class.

## Run All 4 Classroom Cases (Zero Setup)
```bash
python3 login_demo.py --run-all
```
This tests:
1. **Normal Login:** `admin` / `@dm!n_2020`
2. **Comment Bypass:** `admin' --`
3. **Always-True Bypass:** `' OR '1'='1' --`
4. **Stacked `DROP TABLE`:** `admin'; DROP TABLE user_accounts; --`

## Test Individual Payloads Live
```bash
python3 login_demo.py --mode vuln --user "' OR '1'='1' --" --pwd "anything"
python3 login_demo.py --mode safe --user "' OR '1'='1' --" --pwd "anything"
```

## Reference PHP/PostgreSQL Code
See [`login_postgres.php`](login_postgres.php) for the repaired PHP code matching Slides 60–61 (`$conn`, `pg_num_rows`, `--` comment syntax, and `pg_query_params`).

## Optional Full-Web App Demo (Docker)
```bash
docker run --rm -p 3000:3000 bkimminich/juice-shop
```
Open `http://localhost:3000/#/login` and log in as admin using `' OR 1=1--`.
