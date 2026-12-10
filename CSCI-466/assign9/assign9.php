<html>
<head>
<title>Syed Mohammed Ibaad Ul Haq</title>
</head>
<body>

<h2>CSCI 466 Assignment 9</h2>

<form method="POST" action="assign9.php">

<label for="word">Word:</label>
<input type="text" name="word"/>
<label for="count">Count:</label>
<input type="text" name="count"/>

<p>List Type:</p>
<label><input type="radio" name="listtype" value="ordered"/> Ordered</label>
<label><input type="radio" name="listtype" value="unordered"/> Unordered</label><br>

<br><label for="numstart">Number Start:</label>
<select name="numstart">
<?php for ($i = 0; $i <= 9; $i++) { echo "<option value=\"$i\">$i</option>"; } ?>
</select>

<label for="numstep">Number Step:</label>
<select name="numstep">
<?php for ($i = 0; $i <= 9; $i++) { echo "<option value=\"$i\">$i</option>"; } ?>
</select>

<label for="numnums">Number of Rows/Columns:</label>
<select name="numnums">
<?php for ($i = 0; $i <= 9; $i++) { echo "<option value=\"$i\">$i</option>"; } ?>
</select><br>
<br><input type="submit" value="LET'S GOOOO">

</form>

<?php
if ($_SERVER["REQUEST_METHOD"] == "POST") {
    $word = $_POST["word"];
    $count = $_POST["count"];
    $listtype = $_POST["listtype"];

    // Validate word to ensure it's a single word
    if (!empty($word) && ctype_alpha($word) && strpos($word, ' ') === false) {
        // Validate count as a non-negative integer
        if (is_numeric($count) && $count >= 0) {
            echo "<$listtype>\n";
            for ($i = 1; $i <= $count; $i++) {
                echo "<li>$word $i</li>\n";
            }
            echo "</$listtype>\n";
        } else {
            echo "<p>List display parameters not received or invalid.</p>";
        }
    } else {
    echo "<p>List display parameters not received.</p>";
    }


    $numstart = $_POST["numstart"];
    $numstep = $_POST["numstep"];
    $numnums = $_POST["numnums"];

    if (is_numeric($numstart) && is_numeric($numstep) && is_numeric($numnums) &&
        $numstart >= 0 && $numstep >= 0 && $numnums > 0) {
        echo "<table border='1'>\n";
        for ($i = 0; $i <= $numnums; $i++) {
            echo "<tr>\n";
            for ($j = 0; $j <= $numnums; $j++) {
                if ($i === 0 && $j === 0) {
                    echo "<th></th>";
                } elseif ($i === 0) {
                    $headerValue = $numstart + $j * $numstep;
                    echo "<th>$headerValue</th>";
                } elseif ($j === 0) {
                    $headerValue = $numstart + $i * $numstep;
                    echo "<th>$headerValue</th>";
                } else {
                    $cellValue = ($numstart + $i * $numstep) * ($numstart + $j * $numstep);
                    echo "<td>$cellValue</td>";
                }
            }
            echo "</tr>\n";
        }
        echo "</table>\n";
    } else {
        echo "<p>Multiplication parameters not received or invalid.</p>";
    }
}
?>
</body>
</html>
