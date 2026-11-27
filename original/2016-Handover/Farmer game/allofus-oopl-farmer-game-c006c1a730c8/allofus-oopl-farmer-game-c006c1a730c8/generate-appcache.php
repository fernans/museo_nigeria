<?php
	$imagePaths = ['img/'];
	$imageFormats = ['png', 'jpg', 'svg'];

	$fontPaths = ['fonts/'];
	$fontFormats = ['ttf'];

	$stylePaths = ['css/'];
	$styleFormats = ['less', 'css'];

	$scriptPaths = ['js/', 'data/'];
	$scriptFormats = ['js', 'json'];

	$htmlPaths = ['./'];
	$htmlFormats = ['html'];

	print "<pre>";
	print "CACHE MANIFEST" . "\n\n";
	print "#version 1.1 8-1-2013" . "\n\n";
	print "CACHE:";

	function assetsInDir ($path, $types)	{
		foreach($path as $p)	{
			foreach(glob($p.'*') as $filename)	{
				$ext = pathinfo($filename)['extension'];

				if (!$ext && $filename!=$p)	{
					assetsInDir([$filename . '/'], $types);
				}
				else {
					foreach($types as $type)	{
						if ($type==$ext) 	{
							print "http://localhost:8080/build/{$filename}\n";
						}
					}
				}
			}
		}
	}

	print "\n\n#images" . "\n";
	assetsInDir($imagePaths, $imageFormats);

	print "\n\n#fonts" . "\n";
	assetsInDir($fontPaths, $fontFormats);

	print "\n\n#stylesheets" . "\n";
	assetsInDir($stylePaths, $styleFormats);

	print "\n\n#javascript" . "\n";
	assetsInDir($scriptPaths, $scriptFormats);

	print "\n\n#html" . "\n";
	assetsInDir($htmlPaths, $htmlFormats);



	print "</pre>";
?>
