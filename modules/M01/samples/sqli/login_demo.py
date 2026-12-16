#!/usr/bin/env python3
"""Runnable SQL Injection Demo (Slides 60-61).

Compares vulnerable string-formatted SQL (with stacked query execution)
against parameterized queries + PBKDF2 password hashing in SQLite.
"""
import argparse
import hashlib
import hmac
import secrets
import sqlite3
from typing import Tuple


def hash_password(password: str, salt_hex: str) -> str:
    """Derive a salted PBKDF2-SHA256 digest for safe authentication."""
    digest = hashlib.pbkdf2_hmac(
        "sha256", password.encode("utf-8"), bytes.fromhex(salt_hex), 100_000
    )
    return digest.hex()


def init_db() -> sqlite3.Connection:
    """Create a fresh in-memory database seeded with sample user accounts."""
    conn = sqlite3.connect(":memory:")
    conn.execute(
        """
        CREATE TABLE user_accounts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL,
            salt TEXT NOT NULL,
            password_hash TEXT NOT NULL,
            role TEXT NOT NULL
        )
        """
    )
    users = [
        ("admin", "@dm!n_2020", "admin"),
        ("alice", "s3cr3t_alice", "user"),
    ]
    for username, plain, role in users:
        salt = secrets.token_hex(16)
        conn.execute(
            "INSERT INTO user_accounts (username, password, salt, password_hash, role) VALUES (?, ?, ?, ?, ?)",
            (username, plain, salt, hash_password(plain, salt), role),
        )
    conn.commit()
    return conn


def table_exists(conn: sqlite3.Connection, table_name: str = "user_accounts") -> bool:
    """Return True if the target table still exists in SQLite."""
    row = conn.execute(
        "SELECT name FROM sqlite_master WHERE type='table' AND name=?", (table_name,)
    ).fetchone()
    return row is not None


def run_vulnerable_login(user: str, pwd: str) -> Tuple[str, str]:
    """Execute the deliberately vulnerable string-concatenated login query."""
    conn = init_db()
    sql = (
        "SELECT id, username, role FROM user_accounts "
        f"WHERE username='{user}' AND password='{pwd}'"
    )
    try:
        if ";" in user or ";" in pwd:
            # Simulates DB drivers (e.g., PostgreSQL pg_query) permitting stacked queries.
            conn.executescript(sql)
            exists = table_exists(conn)
            status = "TABLE DROPPED" if not exists else "STACKED QUERY EXECUTED"
            return sql, f"{status} (user_accounts exists={exists})"

        rows = conn.execute(sql).fetchall()
        if rows:
            names = ", ".join(f"{r[1]}({r[2]})" for r in rows)
            return sql, f"LOGIN GRANTED -> matched: {names}"
        return sql, "LOGIN DENIED (0 rows)"
    except sqlite3.Error as exc:
        return sql, f"SQL SYNTAX ERROR -> {exc}"
    finally:
        conn.close()


def run_safe_login(user: str, pwd: str) -> Tuple[str, str]:
    """Execute the safe parameterized query with salted password verification."""
    conn = init_db()
    sql = "SELECT id, username, role, salt, password_hash FROM user_accounts WHERE username = ?"
    try:
        row = conn.execute(sql, (user,)).fetchone()
        exists = table_exists(conn)
        if row and hmac.compare_digest(hash_password(pwd, row[3]), row[4]):
            return sql, f"LOGIN GRANTED -> {row[1]}({row[2]}) (table intact={exists})"
        return sql, f"LOGIN DENIED safely (table intact={exists})"
    finally:
        conn.close()


def run_all_cases() -> None:
    """Run all standard classroom scenarios across both vulnerable and safe modes."""
    cases = [
        ("1. Normal Admin Login", "admin", "@dm!n_2020"),
        ("2. Comment Bypass", "admin' --", "wrong_pw"),
        ("3. Always-True Tautology", "' OR '1'='1' --", "wrong_pw"),
        ("4. Stacked DROP TABLE", "admin'; DROP TABLE user_accounts; --", "any"),
    ]
    for title, user, pwd in cases:
        print(f"=== {title} ===")
        print(f"  Inputs : user={user!r}, pwd={pwd!r}")
        v_sql, v_res = run_vulnerable_login(user, pwd)
        s_sql, s_res = run_safe_login(user, pwd)
        print(f"  [VULN] SQL    : {v_sql}")
        print(f"  [VULN] Result : {v_res}")
        print(f"  [SAFE] SQL    : {s_sql}  params=({user!r},)")
        print(f"  [SAFE] Result : {s_res}\n")


def main() -> None:
    parser = argparse.ArgumentParser(description="SQL Injection live demo (Module 1)")
    parser.add_argument("--mode", choices=["vuln", "safe"], help="Query construction mode")
    parser.add_argument("--user", default="admin", help="Username input")
    parser.add_argument("--pwd", default="@dm!n_2020", help="Password input")
    parser.add_argument("--run-all", action="store_true", help="Run all 4 classroom cases")
    args = parser.parse_args()

    if args.run_all or not args.mode:
        run_all_cases()
        return

    runner = run_vulnerable_login if args.mode == "vuln" else run_safe_login
    sql, result = runner(args.user, args.pwd)
    print(f"Mode  : {args.mode}")
    print(f"SQL   : {sql}")
    print(f"Result: {result}")


if __name__ == "__main__":
    main()
