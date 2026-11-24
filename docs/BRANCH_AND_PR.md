# Branch naming and pull requests

Issue #31.

Pull main, then make the branch:

git checkout main
git pull
git checkout -b sprint1/equipment

Our branches so far are sprint0/build-and-test and sprint0/google-test, so this one is sprint1/equipment. The slides also showed names like feature/add-login, bugfix/order-total, and test/product-validation. Each branch should be one change.

Put the code and tests on the branch, then open a pull request into main. In the pull request, write Closes #4. Someone on the team approves it on GitHub before it gets merged.
