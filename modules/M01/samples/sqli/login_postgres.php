<?php
/**
 * login_postgres.php — Corrected PHP/PostgreSQL reference for Slides 60–61.
 * Fixes old deck typos ($conn, pg_num_rows, PostgreSQL '--' comments) and shows
 * the secure parameterized query + password_verify() remediation.
 */

$conn = pg_connect("dbname=user_accounts");

function login_vulnerable($conn, string $user, string $pwd): void {
    // Vulnerable: concatenating user input straight into SQL grammar.
    // Payload: $user = "admin'; DROP TABLE user_accounts; --"
    // (Note: PostgreSQL uses '--' for comments; '#' is a Postgres syntax error.)
    $sql = "SELECT * FROM user_accounts WHERE username='" . $user .
           "' AND password='" . $pwd . "'";
    $result = pg_query($conn, $sql);

    if ($result && pg_num_rows($result) > 0) {
        echo "Admin logged in\n";
    }
}

function login_secure($conn, string $user, string $pwd): void {
    // Secure: bound placeholder ($1) + salted password hash verification.
    $result = pg_query_params(
        $conn,
        "SELECT id, password_hash FROM user_accounts WHERE username = $1",
        [$user]
    );

    if ($result && ($row = pg_fetch_assoc($result))) {
        if (password_verify($pwd, $row['password_hash'])) {
            echo "Admin logged in\n";
        }
    }
}
